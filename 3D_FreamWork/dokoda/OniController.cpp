#include "OniController.h"
#include "OniCameraController.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Core/MathUtil.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Physics/Physics.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include <cmath>

#include "NpcController.h"

namespace
{
	// すり抜ける当たり判定でも、GetLookTarget()の判定で返すタグ
	constexpr const char* TRIGGER_TARGET_TAGS[] = { "Player", "NPC" };
}

void OniController::Update(float dt)
{
	// ポーズ中・シーン切り替え中は操作を受け付けない
	if (Time::IsPaused()) return;

	GameObject* oni = GetOwner(); if (!oni) return;

	auto* camera = oni->GetComponent<OniCameraController>(); if (!camera) return;
	auto* rigidbody = oni->GetComponent<RigidbodyComponent>(); if (!rigidbody) return;

	// 特殊能力 (フリーズ) のクールタイム
	if (freezeCooldown > 0.0f)
	{
		freezeCooldown -= dt;

		if (freezeCooldown < 0.0f)
		{
			freezeCooldown = 0.0f;
		}
	}

	if (IsStunned())
	{
		// 5秒間操作不可
		stunTimer -= dt;
		zoomRemaining = {};
		zoomVelocity = {};
		rigidbody->SetVelocity({ 0.0f, 0.0f, 0.0f });
		return;
	}
	else if (Input::GetKeyDown(KEY_R) && freezeCooldown <= 0.0f)
	{
		// 特殊能力 (フリーズ)
		FreezeNpc();
	}
	else if (Input::GetKeyDown(MOUSE_LEFT))
	{
		const GameObject* target = GetLookTarget();
		// 画面中央がNPCなら、操作できなくする
		if (target && target->GetTag() == "NPC") stunTimer = STUN_DURATION;
		// =========== イベントバス発行を追加しないといけない ===============
		if (target && target->GetTag() == "Player");
	}

	XMFLOAT3 vel{};

	if (Input::GetKeyPress(KEY_W)) vel.z += 1.0f;
	if (Input::GetKeyPress(KEY_S)) vel.z -= 1.0f;
	if (Input::GetKeyPress(KEY_D)) vel.x += 1.0f;
	if (Input::GetKeyPress(KEY_A)) vel.x -= 1.0f;
	if (Input::GetKeyPress(KEY_E)) vel.y += 1.0f;
	if (Input::GetKeyPress(KEY_Q)) vel.y -= 1.0f;

	// 視線の向きを水平にしたものを前にする
	const XMFLOAT3 lookDir = camera->GetLookDirection();
	const XMFLOAT3 forwardXZ = Math::Normalize(XMFLOAT3{ lookDir.x, 0.0f, lookDir.z });

	XMFLOAT3 dir = {
		forwardXZ.x * vel.z + forwardXZ.z * vel.x,
		vel.y,
		forwardXZ.z * vel.z - forwardXZ.x * vel.x
	};

	dir = Math::Normalize(dir);

	// 拡大縮小: 直前の物理で進んだ分を、残りから引く
	zoomRemaining = zoomRemaining - zoomVelocity * dt;

	// 目標の高さは範囲に収める
	const float height = oni->transform.position.y;
	const float targetHeight = Math::Clamp(height + zoomRemaining.y, MIN_ZOOM_HEIGHT, MAX_ZOOM_HEIGHT);
	zoomRemaining.y = targetHeight - height;

	// ホイールを奥に回すと視線の方向へ進み、手前に回すと下がる
	XMFLOAT3 step = lookDir * (Input::GetMouseWheel() * ZOOM_STEP);

	// 高さの上限・下限を超える時は、超えない所まで全体を縮める
	const float nextHeight = targetHeight + step.y;
	const float limitedHeight = Math::Clamp(nextHeight, MIN_ZOOM_HEIGHT, MAX_ZOOM_HEIGHT);
	if (limitedHeight != nextHeight) step = step * ((limitedHeight - targetHeight) / step.y);
	zoomRemaining = zoomRemaining + step;

	// 残りの距離に比例した速度で滑らかに近づける(1フレームで行き過ぎないようにする)
	const float zoomRate = (ZOOM_SPEED * dt > 1.0f) ? 1.0f / dt : ZOOM_SPEED;
	zoomVelocity = zoomRemaining * zoomRate;

	const XMFLOAT3 velocity = dir * MOVE_SPEED + zoomVelocity;

	rigidbody->SetVelocity(velocity);
}

GameObject* OniController::GetLookTarget() const
{
	GameObject* oni = GetOwner(); if (!oni) return nullptr;
	auto* camera = oni->GetComponent<OniCameraController>(); if (!camera) return nullptr;

	// 視点の中心から飛ばす。鬼自身はRaycastの対象外にする
	const XMFLOAT3 origin = oni->transform.position;
	const XMFLOAT3 lookDir = camera->GetLookDirection();

	// 最初にぶつかる普通の当たり判定(無ければ、届く距離の限界まで調べる) トリガーなし探索
	RaycastHit nearest;
	if (!Physics::Raycast(origin, lookDir, LOOK_RANGE, nearest, oni))
	{
		nearest = RaycastHit();
		nearest.distance = LOOK_RANGE;
	}

	// それより手前に対象のタグがあれば、いちばん近い物にする // トリガーあり探索
	for (const char* tag : TRIGGER_TARGET_TAGS)
	{
		RaycastHit hit;
		if (Physics::Raycast(origin, lookDir, nearest.distance, hit, oni, tag, QueryTriggers::Include)
			&& hit.distance < nearest.distance)
		{
			nearest = hit;
		}
	}

	return nearest.object;
}

void OniController::FreezeNpc()
{
	auto* oni = GetOwner();
	if (oni == nullptr) return;

	auto* camera = oni->GetComponent<OniCameraController>();
	if (camera == nullptr) return;

	const DirectX::XMFLOAT3 origin = oni->transform.position;
	const DirectX::XMFLOAT3 lookDirection = camera->GetLookDirection();

	RaycastHit hit{};

	// 視点方向へRayを飛ばす
	const bool isHit = Physics::Raycast(
		origin,
		lookDirection,
		LOOK_RANGE,
		hit,
		oni
	);

	// 何にもHitしなかった場合は処理しない
	if (!isHit) return;

	// Rayの着地点からSphereの判定をとる
	const auto npcs = Physics::OverlapSphere(
		hit.point,
		FREEZE_RANGE,
		"NPC",
		QueryTriggers::Include
	);

	// NPCをフリーズさせられたか
	bool freezeNpc = false;

	for (auto* npc : npcs)
	{
		if (npc == nullptr) continue;

		// HitしたNPCのComponentを取得
		NpcController* npcController = npc->GetComponent<NpcController>();
		if (npcController == nullptr) continue;

		// フリーズ関数を呼び出す
		// npcController->Freeze();

		freezeNpc = true;
	}

	// NPCをフリーズさせられた場合はクールタイムを始める
	if (freezeNpc)
	{
		freezeCooldown = FREEZE_COOLDOWN;
	}
}

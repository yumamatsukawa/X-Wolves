#include "PlayerController.h"
#include "MatchInput.h"
#include "Facing.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/MathUtil.h"
#include "../Engine/Network/Network.h"
#include <cmath>

void PlayerController::Init()
{
	ground = GetOwner()->GetScene()->FindObject("Ground");
}

void PlayerController::Update(float dt)
{
	// ポーズ中・シーン切り替え中は操作を受け付けない(dtが0なのでタイマーも進まない)
	if (Time::IsPaused()) return;

	// ルールはホスト(とオフライン)だけ。操作する人がいない体は動かさない
	auto* identity = GetOwner()->GetComponent<NetworkIdentityComponent>();
	if (!identity || !identity->HasAuthority() || identity->GetOwnerPlayerIndex() < 0) return;

	// PlayerのRigitbodyを取得
	RigidbodyComponent* rigidbody = GetOwner()->GetComponent<RigidbodyComponent>();
	if (!rigidbody || rigidbody->GetBodyType() != BodyType::Dynamic) return;

	// そのプレイヤーの入力(ホスト自身もクライアントも同じ読み方)
	const NetworkInput& input = Network::GetInput(identity->GetOwnerPlayerIndex());

	// 移動処理: カメラの水平の向きを基準にした前後左右
	const float yaw = MatchInput::DecodeYaw(input.lookX);
	const float speed = input.IsButtonDown(MatchInput::RUNNER_DASH) ? DASH_SPEED : WALK_SPEED;
	// 入力の向きだけを長さ1にする(斜め移動が速くならないように)。入力が無ければ0のまま
	const DirectX::XMFLOAT2 direction = Math::Normalize(DirectX::XMFLOAT2{ input.moveX, input.moveY });
	const float side = direction.x * speed;
	const float front = direction.y * speed;

	DirectX::XMFLOAT3 velocity = { 0.f, 0.f, 0.f };
	velocity.x = std::cos(yaw) * side + std::sin(yaw) * front;
	velocity.z = -std::sin(yaw) * side + std::cos(yaw) * front;

	// 進む向きを向く(範囲の端で速度が削られる前の向きを使う)。止まっている時は最後の向きのまま
	if (dt > 0.0f && (velocity.x != 0.0f || velocity.z != 0.0f)) Facing::TurnToward(*GetOwner(), velocity.x, velocity.z, dt);

	if (ground && dt > 0.0f)
	{
		constexpr float RADIUS = 0.5f;   // プレイヤーの半径(はみ出さないように内側にする)
		const auto& area = ground->transform;
		const auto& pos = GetOwner()->transform.position;

		const float halfX = area.scale.x * 0.5f - RADIUS;
		const float halfZ = area.scale.z * 0.5f - RADIUS;

		// 次の位置を範囲に収めて、そこへ届く速度に直す
		const float nextX = Math::Clamp(pos.x + velocity.x * dt, area.position.x - halfX, area.position.x + halfX);
		const float nextZ = Math::Clamp(pos.z + velocity.z * dt, area.position.z - halfZ, area.position.z + halfZ);
		velocity.x = (nextX - pos.x) / dt;
		velocity.z = (nextZ - pos.z) / dt;
	}

	rigidbody->SetVelocity(velocity);
}

#include "OniBlindController.h"
#include "OniCameraController.h"
#include "Match.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/MathUtil.h"
#include "../Engine/Network/Network.h"
#include "../Engine/Render/Image.h"

void OniBlindController::Init()
{
	blindTimer.Complete();   // 最初は目くらましではない

	meshReady = mesh.Init(Mesh::CreateCube());
	material.color = { 1.0f, 1.0f, 1.0f, 1.0f };
	material.lit = false;    // 暗い場面でも白く見せる
}

void OniBlindController::Update(float dt)
{
	// 時間を数えるのはホスト(と1人プレイ)だけ
	auto* identity = GetOwner()->GetComponent<NetworkIdentityComponent>();
	if (!identity || !identity->HasAuthority()) return;

	if (!blindTimer.IsFinished()) blindTimer.Update(dt);

	// 状態を全員に知らせる
	Network::SetSharedValue(Match::GetOniBlindKey(identity->GetOwnerPlayerIndex()), blindTimer.IsFinished() ? 0 : 1);
}

void OniBlindController::Blind()
{
	// 目くらまし中は、時間を延ばさない
	if (blindTimer.IsFinished()) blindTimer.Reset();
}

void OniBlindController::Draw()
{
	auto* identity = GetOwner()->GetComponent<NetworkIdentityComponent>();
	if (!meshReady || !identity) return;

	const int owner = identity->GetOwnerPlayerIndex();
	if (Network::GetSharedValue(Match::GetOniBlindKey(owner), 0) == 0) return;

	// 自分の鬼はカメラの向き、他人の鬼はホストから届いた向き
	float yaw = 0.0f, pitch = 0.0f;
	if (auto* camera = GetOwner()->GetComponent<OniCameraController>())
	{
		yaw = camera->GetYaw();
		pitch = camera->GetPitch();
	}
	else
	{
		yaw = XMConvertToRadians(static_cast<float>(Network::GetSharedValue(Match::GetOniYawKey(owner), 0)));
		pitch = XMConvertToRadians(static_cast<float>(Network::GetSharedValue(Match::GetOniPitchKey(owner), -45)));
	}

	// 視線の先に、視線と向き合うように置く
	Transform board;
	board.position = GetOwner()->transform.position + OniCameraController::MakeLookDirection(yaw, pitch);
	board.rotate = { -XMConvertToDegrees(pitch), XMConvertToDegrees(yaw), 0.0f };
	board.scale = { BOARD_WIDTH, BOARD_HEIGHT, 0.01f };

	mesh.Draw(board, Image::GetCamera3D(), material, Image::GetLight());
}

void OniBlindController::Uninit()
{
	if (meshReady) mesh.Uninit();
	meshReady = false;
}
#include "Player.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Render3D/MeshRenderer.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Network/Network.h"
#include "PlayerController.h"
#include "PlayerCameraController.h"
#include "PlayerInputController.h"

GameObject* CreatePlayer(Scene& scene, const NetworkSpawnInfo& info)
{
	GameObject* player = scene.CreateObject("Player", "Player");
	player->transform.position	= info.position;
	player->transform.scale = { 1.0f, 2.0f, 1.0f };

	// 物理はホスト(とオフライン)だけがDynamic。クライアントのコピーはKinematic(位置はNetworkが書く)
	auto* rigidbody = player->AddComponent<CapsuleRigidbodyComponent>(
		info.hasAuthority ? BodyType::Dynamic : BodyType::Kinematic,
		player->transform.scale.x / 2,
		player->transform.scale.y,
		100.f,
		true
	);
	if (info.hasAuthority)
	{
		// 重力をつける
		rigidbody->SetUseGravity(false);
		// 回転を停止して転倒を防止する
		rigidbody->SetFreezeRotation(true);
	}

	auto* meshRenderer = player->AddComponent<MeshRenderer>(Mesh::CreateCapsule(player->transform.scale.x / 2, player->transform.scale.y));
	meshRenderer->SetColor(0.0f, 0.0f, 0.0f, 1.0f);
	meshRenderer->SetIgnoreScale(true);

	// 同期の印(持ち主)と、位置の同期
	player->AddComponent<NetworkIdentityComponent>()->SetOwnerPlayerIndex(info.ownerPlayerIndex);
	player->AddComponent<NetworkTransformComponent>();

	// 自分が操作する物だけ、カメラと入力を付ける(カメラの向きを同じフレームで送るので、カメラが先)
	if (info.ownerPlayerIndex == Network::GetLocalPlayerIndex())
	{
		player->AddComponent<PlayerCameraController>();
		player->AddComponent<PlayerInputController>();
	}
	// 動かす役(ホストだけ働く)。入力が同じフレームで届くように、後に付ける
	player->AddComponent<PlayerController>();

	return player;
}

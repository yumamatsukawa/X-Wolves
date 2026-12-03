#include "Oni.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Network/Network.h"
#include "OniController.h"
#include "OniCameraController.h"
#include "OniInputController.h"
#include "OniBlindController.h"

GameObject* CreateOni(Scene& scene, const NetworkSpawnInfo& info)
{
	GameObject* oni = scene.CreateObject("Oni", "Oni");
	oni->transform.position = info.position;

	// 物理はホスト(とオフライン)だけがDynamic。クライアントのコピーはKinematic(位置はNetworkが書く)
	auto* rigidbody = oni->AddComponent<SphereRigidbodyComponent>(
		info.hasAuthority ? BodyType::Dynamic : BodyType::Kinematic,
		oni->transform.scale.x / 2,
		100.0f
	);
	if (info.hasAuthority)
	{
		rigidbody->SetUseGravity(false);
		rigidbody->SetFreezeRotation(true);
	}

	// 同期の印(持ち主)と、位置の同期
	oni->AddComponent<NetworkIdentityComponent>()->SetOwnerPlayerIndex(info.ownerPlayerIndex);
	oni->AddComponent<NetworkTransformComponent>();

	// 自分が操作する物だけ、カメラと入力を付ける(カメラの向きを同じフレームで送るので、カメラが先)
	if (info.ownerPlayerIndex == Network::GetLocalPlayerIndex())
	{
		oni->AddComponent<OniCameraController>();
		oni->AddComponent<OniInputController>();
	}
	// 動かす役(ホストだけ働く)。入力が同じフレームで届くように、後に付ける
	oni->AddComponent<OniController>();
	oni->AddComponent<OniBlindController>();

	return oni;
}

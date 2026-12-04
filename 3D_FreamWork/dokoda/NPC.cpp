#include "NPC.h"
#include "NpcController.h"
#include "Match.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Render3D/ModelRenderer.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Behavior/NavGridComponent.h"
#include "../Engine/Network/Network.h"

#include "../Engine/Animation/ModelAnimationComponent.h"
#include "GhostAnimationController.h"

GameObject* CreateNpc(Scene& scene, const NetworkSpawnInfo& info)
{
	// 種類はプレハブ番号から決める
	const NpcType type = static_cast<NpcType>(info.prefabId - Match::NPC_PREFAB_ID);

	GameObject* npc = scene.CreateObject("NPC", "NPC");
	npc->transform.position = info.position;
	npc->transform.scale = { 2.0f, 2.0f, 2.0f };

	// 見た目(大きさの補正0.1 × scale 2 = 0.2倍)
	auto* model = npc->AddComponent<ModelRenderer>(L"Assets/Ghost.fbx", 0.1f);
	// アニメーション(再生役が先)
	npc->AddComponent<ModelAnimationComponent>();
	npc->AddComponent<GhostAnimationController>(GhostAnimationClips{ "Walk", "Run", "Jump", "Idle" });
	
	switch (type)
	{
	case NpcType::Zombie:
		model->SetColor(0.96f, 0.80f, 0.69f, 1.0f);
		break;
	case NpcType::Vampire:
		model->SetColor(0.0f, 1.0f, 0.0f, 1.0f);
		 break;
	case NpcType::Ghost:
		model->SetColor(0.0f, 0.0f, 1.0f, 1.0f);
		break;
	case NpcType::Witch:
		model->SetColor(1.0f, 1.0f, 0.0f, 1.0f);
		break;
	case NpcType::Reaper:
		model->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
		break;
	default:
		break;
	}

	// 物理はホスト(とオフライン)だけがDynamic。クライアントのコピーはKinematic(位置はNetworkが書く)
	auto* rigidbody = npc->AddComponent<CapsuleRigidbodyComponent>(
		info.hasAuthority ? BodyType::Dynamic : BodyType::Kinematic,
		npc->transform.scale.x / 4,
		npc->transform.scale.y,
		100.f
	);
	if (info.hasAuthority)
	{
		// 重力をつけない
		rigidbody->SetUseGravity(true);
		// 回転を停止して転倒を防止する
		rigidbody->SetFreezeRotation(true);
	}

	// 同期の印(持ち主はいない)と、位置の同期
	npc->AddComponent<NetworkIdentityComponent>();
	npc->AddComponent<NetworkTransformComponent>();

	// 歩く役はホストだけ(クライアントは位置を受け取るだけ)
	NavGridComponent* nav = nullptr;
	PathFollowComponent* path = nullptr;
	if (info.hasAuthority)
	{
		GameObject* navigation = scene.FindObject("Navigation");
		if (navigation) nav = navigation->GetComponent<NavGridComponent>();

		path = npc->AddComponent<PathFollowComponent>();
		path->SetPlane(MovePlane::XZ);
		path->SetNavigation(nav);
	}
	npc->AddComponent<NpcController>(nav, path);
	return npc;
}

void RegisterNpcPrefabs()
{
	for (int i = 0; i < static_cast<int>(NpcType::Count); i++)
	{
		Network::RegisterPrefab(Match::NPC_PREFAB_ID + i, CreateNpc);
	}
}
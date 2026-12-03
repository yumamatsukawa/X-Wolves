﻿#include "NPC.h"
#include "NpcController.h"
#include "Match.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Render3D/MeshRenderer.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Behavior/NavGridComponent.h"
#include "../Engine/Network/Network.h"

GameObject* CreateNpc(Scene& scene, const NetworkSpawnInfo& info)
{
	// 種類はプレハブ番号から決める
	const NpcType type = static_cast<NpcType>(info.prefabId - Match::NPC_PREFAB_ID);

	GameObject* npc = scene.CreateObject("NPC", "NPC");
	npc->transform.position = info.position;
	npc->transform.scale = { 1.0f, 2.0f, 1.0f };

	auto* path = npc->AddComponent<PathFollowComponent>();
	path->SetPlane(MovePlane::XZ);
	path->SetNavigation(nav);
	npc->AddComponent<NpcController>(nav, path);

	auto* meshRenderer = npc->AddComponent<MeshRenderer>(Mesh::CreateCapsule(npc->transform.scale.x / 2, npc->transform.scale.y));
	meshRenderer->SetIgnoreScale(true);
	
	switch (type)
	{
	case NpcType::Zombie:  meshRenderer->SetColor(1.0f, 0.0f, 0.0f, 1.0f);
		break;
	case NpcType::Vampire: meshRenderer->SetColor(0.0f, 1.0f, 0.0f, 1.0f);
		 break;
	case NpcType::Ghost:   meshRenderer->SetColor(0.0f, 0.0f, 1.0f, 1.0f);
		break;
	case NpcType::Witch:   meshRenderer->SetColor(1.0f, 1.0f, 0.0f, 1.0f);
		break;
	case NpcType::Reaper:  meshRenderer->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
		break;
	default:
		break;
	}

	// 物理はホスト(とオフライン)だけがDynamic。クライアントのコピーはKinematic(位置はNetworkが書く)
	auto* rigidbody = npc->AddComponent<CapsuleRigidbodyComponent>(
		info.hasAuthority ? BodyType::Dynamic : BodyType::Kinematic,
		npc->transform.scale.x / 2,
		npc->transform.scale.y,
		100.f,
		true
	);
	// 重力をつけない
	rigidbody->SetUseGravity(false);
	// 回転を停止して転倒を防止する
	rigidbody->SetFreezeRotation(true);

	if (info.hasAuthority)
	{
		rigidbody->SetUseGravity(false);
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
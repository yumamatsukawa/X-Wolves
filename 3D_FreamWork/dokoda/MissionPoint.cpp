#include"MissionPoint.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Network/Network.h"
#include "../Engine/Render3D/MeshRenderer.h"
#include "MissionComponent.h"
#include "Match.h"
#include "MatchInput.h"

GameObject* CreateMissionPoint(Scene& scene, const NetworkSpawnInfo& info)
{
	GameObject* mp = scene.CreateObject("MissionPoint", "MissionPoint");
	mp->transform.position = info.position;

	// 同期の印(持ち主はいない)。動かないので、位置の同期は付けない
	mp->AddComponent<NetworkIdentityComponent>();

	auto* mission = mp->AddComponent<MissionComponent>(info.prefabId - Match::MISSION_PREFAB_ID);

	// 見た目: 反応する範囲の大きさの平たい円盤(暗い画面でも見えるように、光の影響を受けない。色は状態で変わる)
	const float diameter = mission->GetRadius() * 2.0f;
	mp->transform.scale = { diameter, 0.1f, diameter };
	auto* meshRenderer = mp->AddComponent<MeshRenderer>(Mesh::CreateSphere());
	meshRenderer->SetUnlit(true);

	return mp;
}

void RegisterMissionPointPrefabs()
{
	for (int missionId = 0; missionId < MatchInput::MISSION_INPUT_COUNT; missionId++)
	{
		Network::RegisterPrefab(Match::MISSION_PREFAB_ID + missionId, CreateMissionPoint);
	}
}

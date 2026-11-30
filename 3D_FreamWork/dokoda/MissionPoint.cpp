#include"MissionPoint.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Data/Csv.h"
#include "../Engine/Render3D/MeshRenderer.h"
#include "MissionComponent.h"

GameObject* CreateMissionPoint(Scene& scene, int missionId, MissionManager* manager)
{
	GameObject* mp = scene.CreateObject("MissionPoint", "MissionPoint");

	auto* mission = mp->AddComponent<MissionComponent>(missionId, manager);

	// 見た目: 反応する範囲の大きさの平たい円盤(暗い画面でも見えるように、光の影響を受けない。色は状態で変わる)
	const float diameter = mission->GetRadius() * 2.0f;
	mp->transform.scale = { diameter, 0.1f, diameter };
	auto* meshRenderer = mp->AddComponent<MeshRenderer>(Mesh::CreateSphere());
	meshRenderer->SetUnlit(true);

	return mp;
}

void CreateMissionPoints(Scene& scene, MissionManager* manager)
{
	const Csv table = Csv::Load(L"Assets/Data/Missions.csv");
	for (int row = 0; row < table.GetRowCount(); row++)
	{
		CreateMissionPoint(scene, table.GetInt(row, "Id", -1), manager);
	}
}

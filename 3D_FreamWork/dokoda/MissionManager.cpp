#include "MissionManager.h"

#include "MissionComponent.h"
#include "Match.h"

#include "../Engine/Core/EventBus.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Data/Csv.h"
#include "../Engine/Network/Network.h"

namespace
{
	// MissionManagerからGameManagerへの通知名
	constexpr const char* MISSION_ENOUGH_COMPLETED = "MissionEnoughCompleted";
	constexpr const char* MISSION_ALL_COMPLETED = "MissionAllCompleted";
}

void MissionManager::Init()
{
	Reset();
}

void MissionManager::Update(float dt)
{
	// MissionPointは最初のUpdateで生成する(Initの時点ではプレハブがまだ登録されていない)
	if (!missionPointsSpawned) SpawnMissionPoints();

	for (int missionIndex = 0; missionIndex < MISSION_COUNT ; missionIndex++)
	{ 
		// すでにクリア済みのMissionは確認しない
		if (missions[missionIndex].isCompleted) continue;

		// MissionPointが生成されているか
		GameObject* missionPoint = missionPoints[missionIndex];
		if (!missionPoint) continue;

		// MissionPointからMissionComponentを取得
		MissionComponent* missionComponent = missionPoint->GetComponent<MissionComponent>();
		if (!missionComponent) continue;

		// MissionComponentが未クリア
		if (!missionComponent->IsCleard()) continue;

		// 配列番号を管理IDとしてクリア状態を更新
		CompleteMission(missionIndex);
	}
}

void MissionManager::Uninit()
{
	for (GameObject*& missionPoint : missionPoints)
	{
		missionPoint = nullptr;
	}
	missionPointsSpawned = false;
}

void MissionManager::Reset()
{
	for (int missionIndex = 0; missionIndex < MISSION_COUNT; missionIndex++)
	{
		// 現在はCSV Mission ID 0～9を固定で使用
		missions[missionIndex].missionID = missionIndex;

		// Manager上のクリア状態を初期化
		missions[missionIndex].isCompleted = false;
	}

	// 達成通知の状態を初期化
	enoughCompletionNotified = false;
	allCompletionNotified = false;
}

bool MissionManager::IsMissionCompleted(int missionIndex) const
{
	// 管理IDの範囲外
	if (missionIndex < 0 || missionIndex >= MISSION_COUNT)
	{
		return false;
	}

	return missions[missionIndex].isCompleted;
}

void MissionManager::SpawnMissionPoints()
{
	// ManagerObjectからSceneを取得
	GameObject* owner = GetOwner();
	if (!owner) return;
	Scene* scene = owner->GetScene();
	if (!scene) return;

	missionPointsSpawned = true;

	const Csv table = Csv::Load(L"Assets/Data/Missions.csv");
	for (int row = 0; row < table.GetRowCount(); row++)
	{
		const int missionID = table.GetInt(row, "Id", -1);
		for (int missionIndex = 0; missionIndex < MISSION_COUNT; missionIndex++)
		{
			// CSVに無いIDは生成しない(未クリアのまま)。同じIDの2行目以降も生成しない
			if (missions[missionIndex].missionID != missionID || missionPoints[missionIndex]) continue;

			const DirectX::XMFLOAT3 position = {
				table.GetFloat(row, "PosX", 0.0f),
				table.GetFloat(row, "PosY", 0.0f),
				table.GetFloat(row, "PosZ", 0.0f) };

			// 全員の画面に出す(持ち主はいないので -1)
			missionPoints[missionIndex] = Network::Spawn(*scene, Match::MISSION_PREFAB_ID + missionID, -1, position);
		}
	}
}

bool MissionManager::CompleteMission(int missionIndex)
{
	// 管理IDの範囲外
	if (missionIndex < 0 || missionIndex >= MISSION_COUNT) return false;

	// すでにクリア済み
	if (missions[missionIndex].isCompleted) return false;

	// Missionをクリア状態に変更
	missions[missionIndex].isCompleted = true;


	// 7個・10個達成を確認
	CheckCompletionEvents();

	return true;
}

int MissionManager::GetCompletedMissionCount() const
{
	// クリアしたmission数
	int completedCount = 0;

	for (const MissionState& mission : missions)
	{
		if (mission.isCompleted)
		{
			completedCount++;
		}
	}

	return completedCount;
}

void MissionManager::CheckCompletionEvents()
{
	// クリア数
	const int completedCount = GetCompletedMissionCount();

	// Missionを7個以上達成した最初の1回だけ通知
	if (!enoughCompletionNotified && completedCount >= CLEAR_COUNT)
	{
		enoughCompletionNotified = true;

		EventBus::Get().Publish(MISSION_ENOUGH_COMPLETED);
	}

	// Missionを10個達成した最初の1回だけ通知
	if (!allCompletionNotified && completedCount >= MISSION_COUNT)
	{
		allCompletionNotified = true;

		EventBus::Get().Publish(MISSION_ALL_COMPLETED);
	}
}
#include "MissionManager.h"

#include "MissionComponent.h"
#include "MissionPoint.h"

#include "../Engine/Core/EventBus.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Scene.h"

namespace
{
	// MissionManagerからGameManagerへの通知名
	constexpr const char* MISSION_ENOUGH_COMPLETED = "MissionEnoughCompleted";
	constexpr const char* MISSION_ALL_COMPLETED = "MissionAllCompleted";
}

void MissionManager::Init()
{
	Reset();

	// MissionPointを生成
	CreateMissionPoints();
}

void MissionManager::Update(float dt)
{
	for (int missionID = 0; missionID < MISSION_COUNT ; missionID++)
	{ 
		// すでにクリア済みのMissionは確認しない
		if (missions[missionID].isCompleted) continue;

		// MissionPointが生成されているか
		GameObject* missionPoint = missionPoints[missionID];
		if (!missionPoint) continue;

		// MissionPointからMissionComponentを取得
		MissionComponent* missionComponent = missionPoint->GetComponent<MissionComponent>();
		if (!missionComponent) continue;

		// MissionComponentが未クリア (関数名を合わせる)
		// if (!missionComponent->IsCleared()) continue;

		// 配列番号を管理IDとしてクリア状態を更新
		CompleteMission(missionID);
	}
}

void MissionManager::Uninit()
{
	for (GameObject*& missionPoint : missionPoints)
	{
		missionPoint = nullptr;
	}
}

void MissionManager::Reset()
{
	for (int missionID = 0; missionID < MISSION_COUNT; missionID++)
	{
		// TypeIDは0~9の固定番号
		missions[missionID].typeID = missionID;

		// Manager上のクリア状態を初期化
		missions[missionID].isCompleted = false;
	}

	// 達成通知の状態を初期化
	enoughCompletionNotified = false;
	allCompletionNotified = false;
}

bool MissionManager::IsMissionCompleted(int missionID) const
{
	// 管理IDの範囲外
	if (missionID < 0 || missionID >= MISSION_COUNT)
	{
		return false;
	}

	return missions[missionID].isCompleted;
}

void MissionManager::CreateMissionPoints()
{
	// ManagerObjectからSceneを取得
	GameObject* owner = GetOwner();
	if (!owner) return;
	Scene* scene = owner->GetScene();
	if (!scene) return;

	for (int missionID = 0;missionID < MISSION_COUNT;missionID++)
	{
		// 現在はTypeID 0~9の固定
		const int typeID = missions[missionID].typeID;

		// missionPointの生成
		missionPoints[missionID] = CreateMissionPoint(*scene, typeID);
	}
}

bool MissionManager::CompleteMission(int missionID)
{
	// 管理IDの範囲外
	if (missionID < 0 || missionID >= MISSION_COUNT) return;

	// すでにクリア済み
	if (missions[missionID].isCompleted) return;

	// Missionをクリア状態に変更
	missions[missionID].isCompleted = true;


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
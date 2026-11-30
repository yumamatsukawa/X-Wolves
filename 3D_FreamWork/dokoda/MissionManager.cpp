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

void MissionManager::CreateMissionPoints()
{
	// ManagerObjectからSceneを取得
	GameObject* owner = GetOwner();
	if (!owner) return;
	Scene* scene = owner->GetScene();
	if (!scene) return;

	for (int missionIndex = 0;missionIndex < MISSION_COUNT;missionIndex++)
	{
		// 現在はTypeID 0~9の固定
		const int missionID = missions[missionIndex].missionID;

		// missionPointの生成
		missionPoints[missionIndex] = CreateMissionPoint(*scene, missionID);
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
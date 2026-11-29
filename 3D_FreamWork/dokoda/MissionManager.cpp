#include "MissionManager.h"

#include "../Engine/Core/EventBus.h"

namespace
{
	// MissionComponentからMissionManagerへのクリア通知
	constexpr const char* MISSION_CLEAR_00 = "MissionClear-0";
	constexpr const char* MISSION_CLEAR_01 = "MissionClear-1";
	constexpr const char* MISSION_CLEAR_02 = "MissionClear-2";
	constexpr const char* MISSION_CLEAR_03 = "MissionClear-3";
	constexpr const char* MISSION_CLEAR_04 = "MissionClear-4";
	constexpr const char* MISSION_CLEAR_05 = "MissionClear-5";
	constexpr const char* MISSION_CLEAR_06 = "MissionClear-6";
	constexpr const char* MISSION_CLEAR_07 = "MissionClear-7";
	constexpr const char* MISSION_CLEAR_08 = "MissionClear-8";
	constexpr const char* MISSION_CLEAR_09 = "MissionClear-9";

	// MissionManagerからGameManagerへの通知名
	constexpr const char* MISSION_ENOUGH_COMPLETED =
		"MissionEnoughCompleted";

	constexpr const char* MISSION_ALL_COMPLETED =
		"MissionAllCompleted";
}

void MissionManager::Init()
{
	Reset();

	// EventBusへの登録
	SubscribeMissionEvents();
}

void MissionManager::Update(float dt)
{
	// MissionManagerはMissionの状態管理のみを担当するため、
	// 現段階では毎フレームの更新処理は行わない
}

void MissionManager::Uninit()
{

}

void MissionManager::Reset()
{
	for (int i = 0; i < MISSION_COUNT; i++)
	{
		// 0～9を仮MissionIDとして使用する
		missions[i].id = i;

		// 全Missionを未クリア状態に戻す
		missions[i].isCompleted = false;
	}

	// 達成通知の状態を初期化
	enoughCompletionNotified = false;
	allCompletionNotified = false;
}

void MissionManager::SubscribeMissionEvents()
{
	EventBus::Get().Subscribe(MISSION_CLEAR_00, [this]()
		{
			CompleteMission(0);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_01, [this]()
		{
			CompleteMission(1);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_02, [this]()
		{
			CompleteMission(2);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_03, [this]()
		{
			CompleteMission(3);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_04, [this]()
		{
			CompleteMission(4);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_05, [this]()
		{
			CompleteMission(5);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_06, [this]()
		{
			CompleteMission(6);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_07, [this]()
		{
			CompleteMission(7);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_08, [this]()
		{
			CompleteMission(8);
		});

	EventBus::Get().Subscribe(MISSION_CLEAR_09, [this]()
		{
			CompleteMission(9);
		});
}

bool MissionManager::CompleteMission(MissionID missionID)
{
	// Mission IDから配列上の位置を取得
	const int missionIndex =
		FindMissionIndex(missionID);

	// 管理していないMission ID
	if (missionIndex < 0)
	{
		return false;
	}

	// すでにクリア済み
	if (missions[missionIndex].isCompleted)
	{
		return false;
	}

	// Missionをクリア状態に変更
	missions[missionIndex].isCompleted = true;

	// 7個・10個達成を確認
	CheckCompletionEvents();

	return true;
}

int MissionManager::FindMissionIndex(MissionID missionID) const
{
	for (int i = 0; i < MISSION_COUNT; i++)
	{
		if (missions[i].id == missionID)
		{
			return i;
		}
	}

	// Mission IDが見つからなかった
	return -1;
}

int MissionManager::GetCompletedMissionCount() const
{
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
	const int completedCount =
		GetCompletedMissionCount();

	// Missionを7個達成した最初の1回だけ通知
	if (!enoughCompletionNotified
		&& completedCount >= CLEAR_COUNT)
	{
		enoughCompletionNotified = true;

		EventBus::Get().Publish(
			MISSION_ENOUGH_COMPLETED);
	}

	// Missionを10個達成した最初の1回だけ通知
	if (!allCompletionNotified
		&& completedCount >= MISSION_COUNT)
	{
		allCompletionNotified = true;

		EventBus::Get().Publish(
			MISSION_ALL_COMPLETED);
	}
}

bool MissionManager::IsMissionCompleted(int missionID) const
{
	// Mission IDから配列上の位置を取得
	const int missionIndex = FindMissionIndex(missionID);

	// 存在しないMission ID
	if (missionIndex < 0)
	{
		return false;
	}

	// Missionのクリア状態を返す
	return missions[missionIndex].isCompleted;
}
#pragma once

#include "../Engine/Core/Component.h"

#include <array>

class MissionManager : public Component
{
private:
	using MissionID = int;

	// Missionの状態
	struct MissionState
	{
		MissionID id;		// ID
		bool isCompleted;	// クリア済みか
	};

	// ミッション数
	static constexpr int MISSION_COUNT = 10;	// Mission総数
	static constexpr int CLEAR_COUNT = 7;		// クリアに必要なクリア数

	// 各ミッションの状態
	std::array<MissionState, MISSION_COUNT> missions{};

	// Missionの達成の通知状況
	bool enoughCompletionNotified = false;		// 7個達成を通知済みか
	bool allCompletionNotified = false;			// 10個達成を通知済みか

public:
	void Init() override;
	void Update(float dt) override;
	void Uninit() override;
	
	void Reset();

	bool IsMissionCompleted(int missionID) const;		// 指定されたMissionがクリア済みか

private:
	void SubscribeMissionEvents();						// Missionクリア通知をEventBusへ登録
	bool CompleteMission(MissionID missionID);			// 指定されたMissionをクリア状態にする
	int FindMissionIndex(MissionID missionID) const;	// Mission IDから配列上の位置を検索
	int GetCompletedMissionCount() const;				// クリア済みMission数を取得
	void CheckCompletionEvents();						// 7個・10個達成時の通知を確認
};
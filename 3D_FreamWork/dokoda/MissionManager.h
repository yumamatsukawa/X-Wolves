#pragma once

#include "../Engine/Core/Component.h"

#include <array>

class GameObject;

class MissionManager : public Component
{
private:
	// Missionの状態
	struct MissionState
	{
		int missionID = -1;		// CSV上のMission ID
		bool isCompleted = false;	// クリア済みか
	};

	// ミッション数
	static constexpr int MISSION_COUNT = 10;	// Mission総数
	static constexpr int CLEAR_COUNT = 7;		// クリアに必要なクリア数

	// missionPoint配列
	std::array<GameObject*, MISSION_COUNT> missionPoints{};
	bool missionPointsSpawned = false;			// missionPointを生成済みか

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

	bool IsMissionCompleted(int missionIndex) const;		// 指定されたMissionがクリア済みか
	int GetCompletedMissionCount() const;				// クリア済みMission数を取得
	int GetMissionCount() const { return MISSION_COUNT; }	// Mission総数を取得

private:
	void SpawnMissionPoints();				// CSVにあるMissionのmissionPointを生成
	bool CompleteMission(int missionIndex);			// 指定されたMissionをクリア状態にする
	void CheckCompletionEvents();						// 7個・10個達成時の通知を確認
};
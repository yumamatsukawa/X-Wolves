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
		int typeID = -1;		// CSV上のMission種類ID
		bool isCompleted;	// クリア済みか
	};

	// ミッション数
	static constexpr int MISSION_COUNT = 10;	// Mission総数
	static constexpr int CLEAR_COUNT = 7;		// クリアに必要なクリア数

	static constexpr int TYPE_COUNT = 3;		// 現在使用するMission種類数

	// missionPoint配列
	std::array<GameObject*, MISSION_COUNT> missionPoints{};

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
	void CreateMissionPoints();				// missionPointの生成
	bool CompleteMission(int missionID);			// 指定されたMissionをクリア状態にする
	int GetCompletedMissionCount() const;				// クリア済みMission数を取得
	void CheckCompletionEvents();						// 7個・10個達成時の通知を確認
};
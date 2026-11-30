#include "MatchStateManager.h"
#include "Match.h"
#include "GameManager.h"
#include "MissionManager.h"
#include "../Engine/Network/Network.h"
#include <cmath>

void MatchStateManager::Init()
{
	// 前の対戦の値が残らないように、開始の時点の値を知らせる
	Share();
}

void MatchStateManager::Update(float dt)
{
	// クライアントになった直後(切断の直後など)は何もしない
	if (Match::IsAuthority()) Share();
}

void MatchStateManager::Share()
{
	if (!gameManager || !missionManager) return;

	// 値が変わった時だけ送られる(残り時間は秒の切り上げなので、1秒に1回)
	Network::SetSharedValue(Match::REMAINING_TIME_KEY, static_cast<int>(std::ceil(gameManager->GetRemainingTime())));
	Network::SetSharedValue(Match::MISSION_DONE_KEY, missionManager->GetCompletedMissionCount());
	Network::SetSharedValue(Match::MISSION_TOTAL_KEY, missionManager->GetMissionCount());
	Network::SetSharedValue(Match::GAME_RESULT_KEY, static_cast<int>(gameManager->GetResult()));
}

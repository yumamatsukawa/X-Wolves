#pragma once
#include "../Engine/Core/Component.h"

class GameManager;
class MissionManager;

// 残り時間・ミッション達成数・勝敗を、画面表示用に全員へ知らせる役(ホストと1人で遊ぶ時だけ置く)
class MatchStateManager : public Component
{
private:
	const GameManager* gameManager = nullptr;
	const MissionManager* missionManager = nullptr;

	void Share();

public:
	MatchStateManager(const GameManager* game, const MissionManager* mission)
		: gameManager(game), missionManager(mission) {}

	void Init() override;
	void Update(float dt) override;
};

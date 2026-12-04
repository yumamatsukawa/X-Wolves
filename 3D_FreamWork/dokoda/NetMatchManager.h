#pragma once
#include "../Engine/Core/Component.h"

class GameManager;

// 対戦の管理役: 鬼と逃走者の出現(ホストとオフライン)と、ロビーへ戻る処理(Esc・切断)
class NetMatchManager : public Component
{
private:
	bool online = false;       // LAN通信の対戦か
	bool disconnected = false; // 通信が切れたか
	GameManager* gameManager;  // 人数を知らせる相手(クライアントはnullptr)

	void SpawnOffline();                      // 1人で遊ぶ時の出現
	void SpawnStartMembers();                 // 開始の時に、全員分を出現させる
	void SpawnMissingRunners();               // 途中で参加した人に、逃走者を出現させる
	bool HasCharacter(int playerIndex) const; // その番号の人の物がもうあるか
	void SpawnRunner(int ownerPlayerIndex, int positionIndex);
	void SpawnOni(int ownerPlayerIndex);
	void ChangeToOni(GameObject* runner); // 見つかった逃走者を鬼にする
	void UpdatePlayerCounts(); // 出現している人数を GameManager に知らせる

public:
	explicit NetMatchManager(GameManager* gameManager) : gameManager(gameManager) {}
	void Init() override;
	void Update(float dt) override;
};

#pragma once
#include "../Engine/Core/Component.h"
#include "NPC.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Core/MathUtil.h"
#include "../Engine/Behavior/PathFollowComponent.h"
#include "../Engine/Core/EventBus.h"

class NavGridComponent;
class NpcController : public Component {
private:
	MoveType moveType = MoveType::Wait; // 現在の行動
	MoveType prevMoveType{}; // 過去の行動
	XMFLOAT3 destination{}; // 移動先
	DestinationType destinationType = DestinationType::Normal; // どの目的地にするかの性格
	NpcAction actionData{}; // 行動に関するデータ

	PathFollowComponent* path = nullptr; // targetへA*探索で進む
	NavGridComponent* nav = nullptr;     // 進める場所の情報

	bool shouldSetDestination = true;    //目的地を設定するかどうか
	float waitTimer = 0.0f;              // 待機時間のタイマー
	float speed = 0.0f;                  // 移動速度
	float prevSpeed = 0.0f;              // 過去の移動速度
	XMFLOAT4 originalColor{};            // フリーズする前の色
	bool colorSaved = false;             // 元の色を覚えたか
	bool showingFrozen = false;          // 今、水色にしているか

	static constexpr float WALK_SPEED = 10; //歩くスピード
	static constexpr float DASH_SPEED = 20; //ダッシュスピード
	static constexpr float TURN_MIN_SPEED = 1.0f; // これより遅い時は向きを変えない

	void NpcSetDestination();            // NPCの次の目的地を設定する処理
	void NpcRandomAction();              //次の行動をランダムに決める
	void UpdateFrozenColor(bool frozen); // フリーズ中は水色にする

	void NpcWait(float dt);   // 一定時間待機させる処理
	void NpcMove(float dt);   // 目的地に向かって移動させる処理
	void NpcDance(float dt);  // ダンス動作をさせる処理
	void NpcSwitch();         // 停電スイッチを押させる
	void NpcJukebox();        // ジュークボックを操作させる
	void NpcFrieze(float dt); // フリーズさせる
	void NpcFirework();       // 花火を撃たせる

	XMFLOAT3 OniDestination(); // 鬼の周辺を目的地にする
	XMFLOAT3 PlayerDestination(); // プレイヤーの近くを目的地にする
	XMFLOAT3 MissionDestination(); // ミッションの近くを目的地にする
	void NpcJump(float dt); // 確率でNPCがJumpするかを決める

	// 進んでいる向きへ体を向ける
	void FaceMoveDirection(float dt);

public:
	NpcController(NavGridComponent* n, PathFollowComponent* p) : path(p), nav(n) {}

	void Init() override;
	void Update(float dt) override;

	void SetMoveType(MoveType type);//MoveTypeの変更
	void SetDestination(XMFLOAT3 pos);// 外部からの目的地の変更
	void SetRangeOfActivity(XMFLOAT3 moveSize); // 行動範囲を決める
	void SetActionType(ActionType actionType) { actionData.NpcPersonality.ActionType = actionType; }

	void SetSpeed(float speed); // スピードを決める

};

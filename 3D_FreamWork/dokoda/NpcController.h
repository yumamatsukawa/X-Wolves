#pragma once
#include "../Engine/Core/Component.h"
#include "NPC.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Core/MathUtil.h"
#include"../Engine/Behavior/PathFollowComponent.h"
#include"../Engine/Core/EventBus.h"
class NavGridComponent;
class NpcController : public Component {
private:
	//NPCの種類
	NpcType Npctype;

	// 現在の行動
	MoveType Movetype;

	// 過去の行動
	MoveType PreviousMovetype;

	// 移動先
	XMFLOAT3 Destination;

	//どの目的地にするかの性格
	DestinationType DestinationType;

	//目的地を設定するかどうか
	bool IsMoving = false;

	//行動に関するデータ
	NpcAction* ActionData;

	// 待機時間
	float WaitTime = 0.0f;

	// 経過時間
	float Timer = 0.0f;

	// 移動速度
	float Speed = 0.0f;

	// 過去の移動速度
	float PreviousSpeed = 0.0f;

	//
	PathFollowComponent* Path = nullptr;

	// 待機時間のタイマー
	float waitTimer = 0;

	//歩くスピード
	float NpcWalkSpeed = 10;
	
	//ダッシュスピード
	float NpcDashSpeed = 20;

	NavGridComponent* nav = nullptr;

	//ジャンプ中か
	bool Jump;

public:
	// コンポーネントの初期化処理
	void Init() override;

	// 毎フレーム実行されるNPCの行動更新処理
	void Update(float dt) override;

	// NPCの次の目的地を設定する処理
	void NpcSetDestination();

	// NPCを一定時間待機させる処理
	void NpcWait(float dt);

	// NPCを目的地に向かって移動させる処理
	void NpcMove(float dt);

	// NPCにダンス動作をさせる処理
	void NpcDance(float dt);

	//NPCに停電スイッチを押させる
	void NpcSwitch();

	//NPCにジュークボックを操作させる
	void NpcJukebox();

	//NPCをフリーズさせる
	void NpcFrieze(float dt);

	//NPCに花火を撃たせる
	void NpcFirework();

	// 目的地が建物と重なっていないか確認する処理
	bool CheckDestination(
		const XMFLOAT3& destination,
		const XMFLOAT3& buildingPosition,
		const XMFLOAT3& buildingSize);

	// ナビゲーション情報を設定する処理
	void Setup(NavGridComponent* navigation);

	//MoveTypeの変更
	void SetMoveType(MoveType type);

	//外部からの目的地の変更
	void SetDestination(XMFLOAT3 pos);

	//次の行動をランダムに決める
	void NpcRandomAction();

	//行動範囲を決める
	void SetRangeOfActivity(float MINMoveX, float MAXMoveX, float MINMoveZ, float MAXMoveZ);

	
	//スピードを決める
	void SetSpeed(float speed);

	//鬼の周辺を目的地にする
	XMFLOAT3 OniDestination();

	//プレイヤーの近くを目的地にする
	XMFLOAT3 PlayerDestination();
	//ミッションの近くを目的地にする
	XMFLOAT3 MissionDestination();
	//確率でNPCがJumpするかを決める
	void NpcJump(float dt);


};

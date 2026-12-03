#pragma once
#include "../Engine/Core/Component.h"
#include "../Engine/Core/Timer.h"
#include "OniCameraController.h"

// 鬼を入力どおりに動かし、画面中央の判定をする(ホストとオフラインだけ働く)
class OniController : public Component
{
private:
	static constexpr float MOVE_SPEED = 8.0f;       // 水平方向の移動速度
	static constexpr float MIN_ZOOM_HEIGHT = 8.0f;  // 一番拡大した時の高さ
	static constexpr float MAX_ZOOM_HEIGHT = 30.0f; // 一番縮小した時の高さ
	static constexpr float ZOOM_STEP = 2.0f;        // ホイール1ノッチで視線方向に進む距離
	static constexpr float ZOOM_SPEED = 8.0f;       // 目標の位置に近づく速さ
	static constexpr float LOOK_RANGE = 200.0f;     // 画面中央の判定が届く距離
	static constexpr float STUN_DURATION = 5.0f;    // NPCを右クリックした時に、操作できなくなる秒数
	static constexpr float INPUT_WAIT_DURATION = 0.5f; // 出現した直後に入力を読まない秒数(逃走者だった時の入力が残るため)
	
	// 特殊能力 (フリーズ)
	static constexpr float FREEZE_RANGE = 5.0f;		// 能力の範囲 (半径)
	static constexpr float FREEZE_COOLDOWN = 30.0f;	// 能力のクールタイム (30秒)
	float freezeCooldown = 0.0f;	// 実際のクールタイム

	XMFLOAT3 zoomRemaining = {}; // 拡大縮小で、これから進む分
	XMFLOAT3 zoomVelocity = {};  // 前のフレームに出した拡大縮小の速度
	float yaw = 0.0f;            // 入力で届いた左右の向き（ラジアン）
	float pitch = -XM_PIDIV4;    // 入力で届いた上下の向き（ラジアン。負で下向き）
	int wheelCount = 0;          // 前に受け取ったホイールの合計の値
	bool hasWheelCount = false;  // ホイールの値を一度でも受け取ったか

	Timer stunTimer{ STUN_DURATION };   // 操作できない時間を数える
	Timer inputWaitTimer{ INPUT_WAIT_DURATION }; // 出現してから入力を読み始めるまでを数える

	// 操作できない残り秒数を全員に知らせる(切り上げ。値が変わった時だけ送られる)
	void ShareStunSeconds(int playerIndex, const Timer& stunTimer);

public:
	void Init() override;
	void Update(float dt) override;

	// 操作できない状態か
	bool IsStunned() const { return !stunTimer.IsFinished(); }
	// 画面中央に映っているオブジェクト（無ければnullptr）
	GameObject* GetLookTarget() const;
	XMFLOAT3 GetLookDirection() const { return OniCameraController::MakeLookDirection(yaw, pitch); }

private:
	void FreezeNpc();	// 特殊能力 (フリーズ) の発動
};

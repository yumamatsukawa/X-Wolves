#pragma once
#include "../Engine/Core/Component.h"
#include <DirectXMath.h>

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
	
	// 特殊能力 (フリーズ)
	static constexpr float FREEZE_RANGE = 5.0f;		// 能力の範囲 (半径)
	static constexpr float FREEZE_COOLDOWN = 30.0f;	// 能力のクールタイム (30秒)
	float freezeCooldown = 0.0f;	// 実際のクールタイム

	XMFLOAT3 zoomRemaining = {}; // 拡大縮小で、これから進む分
	XMFLOAT3 zoomVelocity = {};  // 前のフレームに出した拡大縮小の速度
	float stunTimer = 0.0f;      // 操作できない残り時間（0以下なら操作できる）

public:
	void Update(float dt) override;

	// 操作できない状態か
	bool IsStunned() const { return stunTimer > 0.0f; }
	// 画面中央に映っているオブジェクト（無ければnullptr）
	GameObject* GetLookTarget() const;

private:
	void FreezeNpc();	// 特殊能力 (フリーズ) の発動
};

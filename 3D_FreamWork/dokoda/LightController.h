#pragma once

#include"../Engine/Core/Component.h"
#include"../Engine/Render3D/LightComponent.h"
#include <DirectXMath.h>

// ライトの向き: 近くの逃走者がShift+矢印で回す(判定はホスト。向きは全員に同期する)
class LightController : public Component
{
private:
	static constexpr float CONTROL_RADIUS = 5.0f;   // ライトを回せる距離(水平。仮の値)

	LightComponent* light = nullptr;

	//一秒間の回転角度
	float rotateSpeed = 90.0f;

	//上下方向の制限
	float minPitch = -80.0f;
	float maxPitch = 80.0f;

	//鬼を照らしているか
	bool hitOni = false;
	//目くらまし状態
	bool oniBlind = false;
	//目くらまし経過時間
	float blindTimer = 0.0f;
	//目くらまし持続時間
	float blindDuration = 3.0f;

	//rotateの向きをライトに反映する
	void ApplyDirection();
	//近くの逃走者の入力を調べて、rotateを回す
	void Rotate(float dt);

	//鬼の視界妨害
	void UpdateOniBlind(float dt);

public:
	void Init() override;
	void Update(float dt) override;

	//鬼を見つける
	void CheckOni();
	//鬼に光が当たった時
	void HitOni();

	

	bool IsOniBlind() const
	{
		return oniBlind;
	}
};


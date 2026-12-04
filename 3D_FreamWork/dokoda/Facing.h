#pragma once
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/MathUtil.h"
#include <DirectXMath.h>
#include <cmath>

// ゴーストの体の向き(逃走者とNPCで同じ回り方にする。鬼に見分けられないように)
namespace Facing
{
	constexpr float TURN_SPEED = 720.0f; // 向きを変える速さ(度/秒)
	constexpr float MODEL_YAW_OFFSET = 180.0f; // モデルの正面のずれ(度)。Ghost.fbxの正面は-Z

	// 進む向きへ、Y軸回転を少しずつ近づける
	inline void TurnToward(GameObject& object, float moveX, float moveZ, float dt)
	{
		// Y軸回転θで+Zは(sinθ, 0, cosθ)を向く
		const float target = DirectX::XMConvertToDegrees(std::atan2(moveX, moveZ)) + MODEL_YAW_OFFSET;
		float& angle = object.transform.rotate.y;

		// 差を-180〜180にして近い方向へ回る。1フレームの回転量には上限がある
		const float diff = std::remainder(target - angle, 360.0f);
		const float maxStep = TURN_SPEED * dt;
		angle = std::remainder(angle + Math::Clamp(diff, -maxStep, maxStep), 360.0f);
	}
}

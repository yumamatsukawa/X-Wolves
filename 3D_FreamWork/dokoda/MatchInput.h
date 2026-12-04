#pragma once
#include "../Engine/Network/NetworkInput.h"
#include <DirectXMath.h>
#include <cmath>

// NetworkInput の使い方(ボタンの番号と、視点の向き・ホイールの詰め方)。入力を集める役と、動かす役の両方が使う
// moveX / moveY: 左右・前後の移動(-1〜1)。lookX: 左右の向き÷180度。lookY: 上下の向き÷90度
namespace MatchInput
{
	static constexpr int BUTTON_ACTIVE = 0; // 入力を集めている印(まだ届いていない時と区別する)
	// 1〜15番は役ごとに意味が違う(ホストは、その人の物の役に合わせて読む)
	// 逃走者: ライトを回すキー(Shift+矢印)
	static constexpr int RUNNER_LIGHT_LEFT = 1;
	static constexpr int RUNNER_LIGHT_RIGHT = 2;
	static constexpr int RUNNER_LIGHT_UP = 3;
	static constexpr int RUNNER_LIGHT_DOWN = 4;
	// 逃走者: ミッションId 0〜9 のキーを押しているか(5番がId 0)。範囲内かどうかはホストが調べる
	static constexpr int RUNNER_MISSION_FIRST = 5;
	static constexpr int MISSION_INPUT_COUNT = 10;
	static constexpr int RUNNER_DASH = 15; // 逃走者: ダッシュ(Shift)

	static constexpr int BUTTON_UP = 1;      // 鬼: 上昇
	static constexpr int BUTTON_DOWN = 2;    // 鬼: 下降
	static constexpr int BUTTON_CLICK = 3;   // 鬼: 左クリック
	static constexpr int BUTTON_ABILITY = 4; // 鬼: 特殊能力(Rキー)

	// ホイールは「回した量の合計」を5〜15番のビットに詰めて送る
	static constexpr int WHEEL_SHIFT = 5;
	static constexpr int WHEEL_RANGE = 2048; // 11ビット
	static constexpr float WHEEL_STEPS = 8.0f; // 1ノッチを何目盛りで送るか

	// 向き(ラジアン)を -1〜1 にして入れる / 戻す
	inline float EncodeYaw(float yaw) { return remainder(yaw, XM_2PI) / XM_PI; }
	inline float DecodeYaw(float lookX) { return lookX * XM_PI; }
	inline float EncodePitch(float pitch) { return pitch / XM_PIDIV2; }
	inline float DecodePitch(float lookY) { return lookY * XM_PIDIV2; }

	// ホイールの合計(ノッチ)を入れる
	inline void SetWheelTotal(NetworkInput& input, float total)
	{
		const int steps = static_cast<int>(lround(total * WHEEL_STEPS));
		const int count = ((steps % WHEEL_RANGE) + WHEEL_RANGE) % WHEEL_RANGE;
		input.buttons = static_cast<unsigned short>((input.buttons & ((1 << WHEEL_SHIFT) - 1)) | (count << WHEEL_SHIFT));
	}
	inline int GetWheelCount(const NetworkInput& input) { return input.buttons >> WHEEL_SHIFT; }

	// 前回の値からの差を、ノッチの量にする(一周した時は近い向きに数える)
	inline float GetWheelDelta(int previousCount, int currentCount)
	{
		int diff = (currentCount - previousCount + WHEEL_RANGE) % WHEEL_RANGE;
		if (diff >= WHEEL_RANGE / 2) diff -= WHEEL_RANGE;
		return diff / WHEEL_STEPS;
	}
}

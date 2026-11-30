#pragma once
#include "../Engine/Core/Component.h"

// 鬼の入力を集めて Network に渡す(自分が操作する鬼にだけ付ける)
class OniInputController : public Component
{
private:
	float wheelTotal = 0.0f;   // ホイールを回した量の合計(ノッチ)

public:
	void Update(float dt) override;
};

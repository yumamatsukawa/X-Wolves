#pragma once
#include "../Engine/Core/Component.h"

// 逃走者の入力を集めて Network に渡す(自分が操作する逃走者にだけ付ける)
class PlayerInputController : public Component
{
public:
	void Update(float dt) override;
};

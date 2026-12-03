#pragma once
#include "../Engine/Core/Component.h"

class GameObject;
// 逃走者を入力どおりに動かす(ホストとオフラインだけ働く)
class PlayerController : public Component {
private:
	static constexpr float WALK_SPEED = 10.0f; // 歩く速さ(NPCの歩きと同じ。鬼に見分けられないように)
	static constexpr float DASH_SPEED = 20.0f; // ダッシュの速さ(NPCのダッシュと同じ)
	GameObject* ground = nullptr;

public:
	void Init() override;
	void Update(float dt) override;

};
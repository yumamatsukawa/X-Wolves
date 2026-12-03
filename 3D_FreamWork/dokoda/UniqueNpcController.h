#pragma once
#include "../Engine/Physics/RigidbodyComponent.h"
#include"UniqueNpc.h"
class NavGridComponent;
class UniqueNpcController : public Component {
private:

	UniqueNpcType Npctype;
public:
	// コンポーネントの初期化処理
	void Init() override;

	// 毎フレーム実行されるNPCの行動更新処理
	void Update(float dt) override;

	void VampireLight();
};
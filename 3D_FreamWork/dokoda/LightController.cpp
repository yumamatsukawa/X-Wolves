#include"LightController.h"
#include"../Engine/Core/Component.h"
#include"../Engine/Render3D/LightComponent.h"
#include"Match.h"
#include"MatchInput.h"
#include"../Engine/Core/GameObject.h"
#include"../Engine/Core/Scene.h"
#include"../Engine/Network/Network.h"
#include "../Engine/Core/GameEngine.h"
#include<algorithm>
#include<cmath>

void LightController::Init() 
{
	light = GetOwner()->GetComponent<LightComponent>();
	ApplyDirection();
}

void LightController::ApplyDirection()
{
	if (!light) return;

	// rotate(度)から向きを作る: y=0で+Z、yが増えると右、xが増えると下
	const Transform& transform = GetOwner()->transform;
	const float pitch = DirectX::XMConvertToRadians(transform.rotate.x);
	const float yaw = DirectX::XMConvertToRadians(transform.rotate.y);
	const float cosPitch = std::cos(pitch);

	light->SetDirection({ std::sin(yaw) * cosPitch, -std::sin(pitch), std::cos(yaw) * cosPitch });
}

void LightController::Update(float dt) 
{
	// 回すのはホスト(と1人で遊ぶ時)だけ。クライアントの向きはNetworkが書く
	if (Match::IsAuthority()) Rotate(dt);

	//ライトの向きに反映する
	ApplyDirection();
}

void LightController::Rotate(float dt)
{
	Transform& transform = GetOwner()->transform;

	// 近くの逃走者が押している向きを調べる(何人押していても速さは同じ)
	bool left = false, right = false, up = false, down = false;
	for (GameObject* runner : GetOwner()->GetScene()->FindObjectsWithTag("Player"))
	{
		auto* identity = runner->GetComponent<NetworkIdentityComponent>();
		if (!identity || identity->GetOwnerPlayerIndex() < 0) continue;   // 操作する人がいない体

		const float x = runner->transform.position.x - transform.position.x;
		const float z = runner->transform.position.z - transform.position.z;
		if (x * x + z * z > CONTROL_RADIUS * CONTROL_RADIUS) continue;

		const NetworkInput& input = Network::GetInput(identity->GetOwnerPlayerIndex());
		if (input.IsButtonDown(MatchInput::RUNNER_LIGHT_LEFT)) left = true;
		if (input.IsButtonDown(MatchInput::RUNNER_LIGHT_RIGHT)) right = true;
		if (input.IsButtonDown(MatchInput::RUNNER_LIGHT_UP)) up = true;
		if (input.IsButtonDown(MatchInput::RUNNER_LIGHT_DOWN)) down = true;
	}

	float rotateAmount = rotateSpeed * dt;

	//左右回転
	if (left)
	{
		transform.rotate.y -= rotateAmount;
	}
	if (right)
	{
		transform.rotate.y += rotateAmount;
	}

	//上下回転
	if (up)
	{
		transform.rotate.x -= rotateAmount;
	}
	if (down)
	{
		transform.rotate.x += rotateAmount;
	}

	//真上、真下まで回りこまないように制限
	if (transform.rotate.x < minPitch)
	{
		transform.rotate.x = minPitch;
	}

	if (transform.rotate.x > maxPitch)
	{
		transform.rotate.x = maxPitch;
	}
}
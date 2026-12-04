#include "LightController.h"
#include "../Engine/Core/Component.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Render3D/LightComponent.h"
#include "../Engine/Network/Network.h"
#include "../Engine/Physics/Physics.h"
#include "../Engine/Core/MathUtil.h"
#include "Match.h"
#include "MatchInput.h"
#include"../Engine/Core/Input.h"
#include "OniBlindController.h"

void LightController::Init() 
{
	light = GetOwner()->GetComponent<LightComponent>();
	
	if (!light)
		return;

	//射程
	light->SetRange(1000.0f);
	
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

	light->SetDirection({ std::sin(yaw) * cosPitch,
						 -std::sin(pitch),
						  std::cos(yaw) * cosPitch });
}

void LightController::Update(float dt) 
{
	//****New****//
	//LでLight　On/OFF状態の切り替え
	if (Input::GetKeyDown(KEY_L))
	{
		SwitchLight();
	}
	//****New****//


	// 回すのはホスト(と1人で遊ぶ時)だけ。クライアントの向きはNetworkが書く
	if (Match::IsAuthority()) Rotate(dt);

	//****New****//
	if (lightOn)
	{
		CheckOni();
	}
	//****New****//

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

	//左右上下回転
	if (left)  transform.rotate.y -= rotateAmount;
	if (right) transform.rotate.y += rotateAmount;
	if (up)    transform.rotate.x -= rotateAmount;
	if (down)  transform.rotate.x += rotateAmount;

	//真上、真下まで回りこまないように制限
	if (transform.rotate.x < minPitch) transform.rotate.x = minPitch;
	if (transform.rotate.x > maxPitch) transform.rotate.x = maxPitch;

}

void LightController::CheckOni()
{
	if (!light) return;

	//****New****//
	if (!lightOn)return;

	//ライトの位置
	if (light->GetLightType() != LightType::Spot) return;
	//****New****//


	//ライトの実際の位置,向き,範囲
	const XMFLOAT3 lightPos = light->GetWorldPosition();
	const XMFLOAT3 lightDir = light->GetWorldDirection();
	const float range = light->GetRange();

	//ライトの範囲内にいる鬼を取得
	std::vector<GameObject*> onis =
		Physics::OverlapSphere(
			lightPos,
			range,
			"Oni",
			QueryTriggers::Include
		);

	for (GameObject* oni : onis)
	{
		if (!oni) continue;

		//ライトから鬼へのベクトル
		XMFLOAT3 toOni = oni->transform.position - lightPos;

		toOni = Math::Normalize(toOni);

		//ライト方向と鬼方向の内積
		const float dot = Math::Dot(lightDir, toOni);

		//outerAngleをcosに変換
		const float outerRadians = DirectX::XMConvertToRadians(light->GetOuterAngle());
		const float cosOuter = std::cos(outerRadians);

		//spotlightの円錐外は対象外
		if (dot < cosOuter) continue;

		if (auto* blind = oni->GetComponent<OniBlindController>()) blind->Blind();
	}
}

//****New****//
void LightController::SwitchLight()
{
	if (!light) return;

	//ライトON/OFF切り替え
	lightOn = !lightOn;

	//有効状態を変更
	light->SetEnabled(lightOn);
}
//****New****//

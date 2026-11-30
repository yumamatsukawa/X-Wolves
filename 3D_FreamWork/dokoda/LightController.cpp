#include "../Engine/Core/GameEngine.h"
#include"../Engine/Physics/Physics.h"
#include"../Engine/Core/Input.h"
#include"LightController.h"
#include"../Engine/Core/Component.h"
#include"../Engine/Render3D/LightComponent.h"
#include<algorithm>
#include<cmath>
#include "../Engine/Core/MathUtil.h"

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
	Transform& transform = GetOwner()->transform;

	float rotateAmount = rotateSpeed * dt;

	//左右回転
	if (Input::GetKeyPress(KEY_SHIFT) && Input::GetKeyPress(KEY_LEFT))
	{
		transform.rotate.y -= rotateAmount;
	}
	if (Input::GetKeyPress(KEY_SHIFT) && Input::GetKeyPress(KEY_RIGHT))
	{
		transform.rotate.y += rotateAmount;
	}

	//上下回転
	if (Input::GetKeyPress(KEY_SHIFT) && Input::GetKeyPress(KEY_UP))
	{
		transform.rotate.x -= rotateAmount;
	}
	if (Input::GetKeyPress(KEY_SHIFT) && Input::GetKeyPress(KEY_DOWN))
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

	//ライトの向きに反映する
	ApplyDirection();

	CheckOni();

	if (hitOni)
	{
		HitOni();
	}

	UpdateOniBlind(dt);
}

void LightController::CheckOni()
{
	hitOni = false;

	if (!light)
		return;

	//ライトの位置
	if (light->GetLightType() != LightType::Spot)
		return;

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
		if (!oni)
			continue;

		//ライトから鬼へのベクトル
		XMFLOAT3 toOni =
		{
			oni->transform.position.x - lightPos.x,
			oni->transform.position.y - lightPos.y,
			oni->transform.position.z - lightPos.z,
		};


		toOni = Math::Normalize(toOni);

		//ライト方向と鬼方向の内積
		const float dot =
			lightDir.x * toOni.x +
			lightDir.y * toOni.y +
			lightDir.z * toOni.z;

		//outerAngleをcosに変換
		const float outerRadians =
			DirectX::XMConvertToRadians(
				light->GetOuterAngle()
			);

		const float cosOuter =
			std::cos(outerRadians);

		//spotlightの円錐外は対象外
		if (dot < cosOuter)
			continue;

		//円錐の中にいる
		//次に壁などに遮られていないかを確認
		RaycastHit hit;

		if (Physics::Raycast(
			lightPos,
			toOni,
			range,
			hit,
			GetOwner()))
		{
			//最初に当たった物か鬼なら、光が届いている
			if (hit.object == oni)
			{
				hitOni = true;
				return;
			}
		}	
	}
}


void LightController::HitOni()
{
	if (!oniBlind)
	{
		oniBlind = true;
		blindTimer = 0.0f;
	}
}

void LightController::UpdateOniBlind(float dt)
{
	if (!oniBlind)
		return;

	blindTimer += dt;

	//３秒経過したら解除
	if (blindTimer >= blindDuration)
	{
		oniBlind = false;
		blindTimer = 0.0f;
	}

}

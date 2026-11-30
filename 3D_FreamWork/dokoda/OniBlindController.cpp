#include"OniBlindController.h"
#include"LightController.h"
#include"../Engine/Core/GameObject.h"
#include"../Engine/Core/Scene.h"
#include"../Engine/Render/Image.h"
void OniBlindController::Init()
{
	GameObject* oni = GetOwner();
	if (!oni)
		return;

	Scene* scene = oni->GetScene();
	if (!scene)
		return;

	GameObject* lightObject = 
		scene->FindObjectWithTag("Light");

	if (!lightObject)
		return;

	lightController = 
		lightObject->GetComponent<LightController>();
}

void OniBlindController::Draw()
{
	if (!lightController)
		return;

	if (!lightController->IsOniBlind())
		return;

	Image::DrawRect(
		{ 0.0f,0.0f },//描画中心ポイント
		{ Graphics::width,Graphics::height },
		{ 0.0f,0.0f,0.0f,1.0f }//RGBA
	);
}
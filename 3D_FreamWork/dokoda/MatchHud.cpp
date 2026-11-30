#include "MatchHud.h"
#include "MatchHudController.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"

GameObject* CreateMatchHud(Scene& scene)
{
	GameObject* hud = scene.CreateObject("MatchHud", "UI");
	hud->AddComponent<MatchHudController>();
	return hud;
}

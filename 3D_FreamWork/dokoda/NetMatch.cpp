#include "NetMatch.h"
#include "NetMatchManager.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"

GameObject* CreateNetMatch(Scene& scene, GameManager* gameManager)
{
	GameObject* netMatch = scene.CreateObject("NetMatch", "Manager");
	netMatch->AddComponent<NetMatchManager>(gameManager);
	return netMatch;
}

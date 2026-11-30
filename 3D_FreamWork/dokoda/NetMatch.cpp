#include "NetMatch.h"
#include "NetMatchManager.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"

GameObject* CreateNetMatch(Scene& scene)
{
	GameObject* netMatch = scene.CreateObject("NetMatch", "Manager");
	netMatch->AddComponent<NetMatchManager>();
	return netMatch;
}

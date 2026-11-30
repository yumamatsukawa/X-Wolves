#include "MatchState.h"
#include "MatchStateManager.h"
#include "GameManager.h"
#include "MissionManager.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"

GameObject* CreateMatchState(Scene& scene, GameObject* managerObject)
{
	if (!managerObject) return nullptr;

	GameObject* matchState = scene.CreateObject("MatchState", "Manager");
	matchState->AddComponent<MatchStateManager>(
		managerObject->GetComponent<GameManager>(),
		managerObject->GetComponent<MissionManager>());
	return matchState;
}

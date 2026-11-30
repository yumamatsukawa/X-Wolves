#include "LobbyMenu.h"
#include "LobbyController.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"

GameObject* CreateLobbyMenu(Scene& scene)
{
	GameObject* lobbyMenu = scene.CreateObject("LobbyMenu", "Manager");
	lobbyMenu->AddComponent<LobbyController>();
	return lobbyMenu;
}

#include "Match.h"
#include "LobbyScene.h"
#include "GameScene.h"
#include "../Engine/Core/SceneManager.h"
#include "../Engine/Network/Network.h"

namespace Match
{
	bool offline = true;
	bool offlineAsOni = true;

	bool IsAuthority()
	{
		return offline || Network::GetState() == NetworkState::Hosting;
	}

	void RegisterScenes()
	{
		Network::RegisterScene(LOBBY_SCENE_ID, [] { SceneManager::Get().ChangeScene<LobbyScene>(); });

		// この関数が呼ばれるのは通信の時だけ(1人で遊ぶ時はロビーが直接切り替える)
		Network::RegisterScene(GAME_SCENE_ID, [] {
			offline = false;
			SceneManager::Get().ChangeScene<GameScene>();
		});
	}
}

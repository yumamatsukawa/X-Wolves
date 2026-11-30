#include "LobbyScene.h"
#include "LobbyMenu.h"
#include "Match.h"
#include "../Engine/Core/EventBus.h"
#include "../Engine/Network/Network.h"

void LobbyScene::Init()
{
    // 同じIDのゲームどうしだけつながる
    Network::SetGameId("Dokoda");
    Match::RegisterScenes();

    CreateLobbyMenu(*this);

    // このシーンの準備ができた(必ず最後に呼ぶ)
    Network::NotifySceneReady(*this, Match::LOBBY_SCENE_ID);
}

void LobbyScene::Uninit()
{
    // ゲーム画面へ切り替える時も通るので、接続は切らない
    Network::ClearHandlers();
    EventBus::Get().Clear();

    Scene::Uninit();
}

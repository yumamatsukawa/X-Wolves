#include "GameScene.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Behavior/NavGridComponent.h"
#include "../Engine/Render/Image.h"
#include "../Engine/Core/EventBus.h"
#include "../Engine/Network/Network.h"

#include "Light.h"
#include "Map.h"
#include "NPC.h"
#include "ManagerObject.h"
#include "GameManager.h"
#include "Navigation.h"
#include "NpcSpawner.h"
#include "NetMatch.h"
#include "Match.h"
#include "MatchState.h"
#include "MatchHud.h"

// ゲームシーンの暗さ(仮の値。大きくすると明るくなる)
static constexpr XMFLOAT3 NIGHT_LIGHT_COLOR{ 0.5f, 0.5f, 0.5f };    // 平行光源の色・強さ(元は1.0)
static constexpr XMFLOAT3 NIGHT_AMBIENT_COLOR{ 0.25f, 0.25f, 0.25f };  // 環境光(元は0.25)

void GameScene::Init()
{
    Match::RegisterScenes();
    // デバッグ機能
    RigidbodyComponent::SetDebugDrawEnabled(true);// コライダーの範囲を可視化
    NavGridComponent::SetDebugDrawEnabled(true);  // ナビゲーションの歩ける範囲を可視化

    // シーン全体を暗くする(元の値は覚えておく)
    Light& sunLight = Image::GetLight();
    originalLight = sunLight;
    sunLight.color = NIGHT_LIGHT_COLOR;
    sunLight.ambient = NIGHT_AMBIENT_COLOR;

    CreateGround(*this);
    CreateLight(*this);
	CreateObjects(*this);

    // ゲームの管理役(制限時間・勝敗・イベント)は、ホストと1人で遊ぶ時だけ動かす
    GameObject* manager = nullptr;
    if (Match::IsAuthority())
    {
        manager = CreateManagerObject(*this);
        StartMatch(manager);
    }

    // 鬼と逃走者はここから出現する(出現した人数は GameManager に知らせる)
    CreateNetMatch(*this, manager ? manager->GetComponent<GameManager>() : nullptr);
    auto* navigation = CreateNavigation(*this);

    // NPCを動かす管理役は、ホストと1人で遊ぶ時だけ(参加者の画面には、Network が出してくれる)
    if (Match::IsAuthority()) CreateNpcSpawner(*this, navigation->GetComponent<NavGridComponent>());

    if (manager) CreateMatchState(*this, manager);   // 残り時間などを全員に知らせる
    CreateMatchHud(*this);                           // 画面表示は各PCで作る

    // このシーンの準備ができた(必ず最後に呼ぶ)
    Network::NotifySceneReady(*this, Match::GAME_SCENE_ID);
}

void GameScene::Uninit()
{
    // this を使うラムダ(NpcController など)を登録しているので、シーンが消える前に登録を消す(接続は切らない)
    Network::ClearHandlers();
    EventBus::Get().Clear();

    Scene::Uninit();

    // 平行光源を元に戻す
    Image::GetLight() = originalLight;
}

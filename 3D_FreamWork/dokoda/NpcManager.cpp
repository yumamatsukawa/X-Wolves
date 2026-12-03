#include "NpcManager.h"

#include "NpcController.h"
#include "Map.h"
#include "Match.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Behavior/NavGridComponent.h"
#include "../Engine/Core/MathUtil.h"
#include "../Engine/Network/Network.h"

void NpcManager::SpawnNpcs()
{
    Scene* scene = GetOwner()->GetScene();
    auto* ground = scene->FindObject("Ground"); if (!ground) return;
    XMFLOAT3 size = ground->transform.scale / 2;
    for (int i = 0; i < MAX_NPC; i++)
    {
        // 歩ける場所を探す(最大100回)
        for (int tryCount = 0; tryCount < 100; tryCount++)
        {
            XMFLOAT3 pos{ Math::RandomRange(-size.x, size.x), 1.0f, Math::RandomRange(-size.z, size.z) };
            if (!navigation->GetGrid().IsWalkable(pos)) continue;

            NpcType type = static_cast<NpcType>(Math::RandomRange(0, static_cast<int>(NpcType::Count) - 1));
            GameObject* npc = Network::Spawn(*scene, Match::NPC_PREFAB_ID + static_cast<int>(type), -1, pos); if (!npc) break;
            NpcController* npcController = npc->GetComponent<NpcController>(); if (!npcController) break;
            npcController->SetRangeOfActivity(size);
            npcController->SetActionType(ActionType::Motion);
            NPCList.push_back(npc);
            break;
        }
    }
}

void NpcManager::Init()
{
    // ダンスイベント
    EventBus::Get().Subscribe("Dance", [this]() {
        OnDanceEvent();
    });

    // ジュークボックスイベント
    EventBus::Get().Subscribe("Jukebox", [this]() {
        OnJukeboxEvent();
    });

    // スイッチイベント
    EventBus::Get().Subscribe("Switch", [this]() {
        OnSwitchEvent();
    });
    
    // フリーズイベント
    EventBus::Get().Subscribe("Frieze", [this]() {
        OnFriezeEvent();
    });
    
    // 花火イベント
    EventBus::Get().Subscribe("Firework", [this]() {
        OnFireworkEvent();
    });
}

void NpcManager::Update(float dt)
{
    if (spawned || !navigation || !navigation->IsBaked()) return;
    spawned = true;
    SpawnNpcs();
}

// NPC数を取得
int NpcManager::GetNpcCount() const
{
    return static_cast<int>(NPCList.size());
}

// NPCを取得
GameObject* NpcManager::GetNpc(int index)
{
    if (index < 0 || index >= NPCList.size())
    {
        return nullptr;
    }

    return NPCList[index];
}

//イベント系の関数
void NpcManager::OnSwitchEvent()
{

    //スイッチの位置を受け取る
    XMFLOAT3 switchPosition = GetOwner()->GetScene()->FindObject("Switch")->transform.position;

    //全NPCからランダムにn体選ぶ
   //今はとりあえず1体にしてる
    int n = Math::RandomRange(1, 1);
    for (int i = 0; i < n; i++)
    {
        //全NPCからランダムに一体選ぶ
        int random = Math::RandomRange(0, GetNpcCount()-1);
        GameObject* npc = GetNpc(random);

        // NPCに付いているNpcControllerを取得
        NpcController* controller =
            npc->GetComponent<NpcController>();
        // 行動タイプを変更
        controller->SetMoveType(MoveType::Switch);
        //目的地を停電スイッチに変更
        controller->SetDestination(switchPosition);
    }
}

void NpcManager::OnDanceEvent()
{
    //全NPCを行動をダンスにする
    for (int i = 0; i < GetNpcCount(); i++)
    {
        GameObject* npc = GetNpc(i);
        // NPCに付いているNpcControllerを取得
        NpcController* controller =
            npc->GetComponent<NpcController>();
        // 行動タイプを変更
        controller->SetMoveType(MoveType::Dance);
        //スピードを0に変更
        controller->SetSpeed(0.0f);
    }

}

void NpcManager::OnJukeboxEvent()
{
    //ジュークボックスの位置を受け取る
    XMFLOAT3 JukeboxPosition = GetOwner()->GetScene()->FindObject("Jukebox")->transform.position;
    //全NPCからランダムにn体選ぶ
    //今はとりあえず1体にしてる
    int n = Math::RandomRange(1, 1);
    for (int i = 0; i < n; i++)
    {
        int random = Math::RandomRange(0, GetNpcCount()-1);
        GameObject* npc = GetNpc(random);
        // NPCに付いているNpcControllerを取得
        NpcController* controller =
            npc->GetComponent<NpcController>();
        // 行動タイプを変更
        controller->SetMoveType(MoveType::Jukebox);
        //目的地をジュークボックスに変更
        controller->SetDestination(JukeboxPosition);
    }
 
}

void NpcManager::OnFriezeEvent()
{
    //全NPCを行動をフリーズにする
    for (int i = 0; i < GetNpcCount(); i++)
    {
        GameObject* npc = GetNpc(i);
        // NPCに付いているNpcControllerを取得
        NpcController* controller =
            npc->GetComponent<NpcController>();
        // 行動タイプを変更
        controller->SetMoveType(MoveType::Frieze);
        //スピードを0に変更
        controller->SetSpeed(0.0f);
    }
}

void NpcManager::OnFireworkEvent()
{
    //花火の位置を受け取る
    XMFLOAT3 FireworkPosition = GetOwner()->GetScene()->FindObject("Firework")->transform.position;
    //全NPCからランダムにn体選ぶ
    //今はとりあえず1体にしてる
    int n = Math::RandomRange(1, 1);
    for (int i = 0; i < n; i++)
    {
        int random = Math::RandomRange(0, GetNpcCount()-1);
        GameObject* npc = GetNpc(random);
        // NPCに付いているNpcControllerを取得
        NpcController* controller =
            npc->GetComponent<NpcController>();
        // 行動タイプを変更
        controller->SetMoveType(MoveType::Firework);
        //目的地をジュークボックスに変更
        controller->SetDestination(FireworkPosition);
    }

}



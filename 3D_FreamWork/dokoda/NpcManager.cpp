#include "NpcManager.h"

#include "NpcController.h"
#include "Map.h"
#include "../Engine/Core/Scene.h"
#include "NPC.h"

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

   
    Scene* scene = this->GetOwner()->GetScene();

    for (int i = 0; i < NPC_MAX; i++)
    {
        XMFLOAT3 pos;
        NpcController* Controller;
        float MINMoveX;
        float MAXMoveX;
        float MINMoveZ;
        float MAXMoveZ;
        while (true)
        {

            //範囲内でランダム内地を取得するプログラム
            MINMoveX = -45.0f;
            MAXMoveX = 45.0f;
            MINMoveZ = -45.0f;
            MAXMoveZ = 45.0f;
            float x = Math::RandomRange(MINMoveX, MAXMoveX);
            float z = Math::RandomRange(MINMoveZ, MAXMoveZ);
            //ここに建物の位置とサイズを取得する処理を追加する必要があります。
            // (建物の判定は未実装。今は位置とサイズを0にして呼んでいる)

            // 目的地が建物と重なっていないかチェック
            if (Controller->CheckDestination({ x, 0.0f, z }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }))
            {
                pos = { x, 0.0f, z };
                break;
            }
        }

        //ランダムにNPCのタイプを決める
        NpcType type = (NpcType)Math::RandomRange(0, (int)NpcType::Count -1);
        GameObject* npc = CreateNpc(*scene, type, pos);
        Controller =npc->GetComponent<NpcController>();
        //NPCの行動範囲を設定
        Controller->SetRangeOfActivity(MINMoveX, MAXMoveX, MINMoveZ, MAXMoveZ);
        // 管理リストに登録
        NPCList.push_back(npc);

    }
}

void NpcManager::Update(float dt)
{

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



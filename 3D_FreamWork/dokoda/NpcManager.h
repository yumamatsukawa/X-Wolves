#pragma once

#include "../Engine/Core/Component.h"
#include "NPC.h"

#include <vector>

class GameObject;
class NavGridComponent;
#define MAX_NPC (10)

class NpcManager : public Component
{
private:
    std::vector<GameObject*> NPCList;// NPCの管理リスト
    NavGridComponent* navigation = nullptr; // 歩ける場所を調べる格子
    bool spawned = false; // 出現させたか

    void SpawnNpcs(); // NPCの生成

public:
    NpcManager(NavGridComponent* navigation) : navigation{ navigation } {}

    void Init() override;
    void Update(float dt) override;

    int GetNpcCount() const;       // NPCの数を取得
    GameObject* GetNpc(int index); // NPCを取得

    void OnDanceEvent();    // ダンスイベントを受け取ったときの処理
    void OnJukeboxEvent();  // ジュークボックスイベントを受け取ったときの処理
    void OnSwitchEvent();   // スイッチイベントを受け取ったときの処理
    void OnFriezeEvent();   // フリーズするイベントを受け取ったとき
    void OnFireworkEvent(); // 花火のイベントの処理
};
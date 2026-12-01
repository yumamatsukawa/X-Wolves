#pragma once

#include "../Engine/Core/Component.h"
#include "NPC.h"

#include <vector>

class Scene;
class GameObject;
class NpcController;
class NavGridComponent;
#define NPC_MAX (10)

class NpcManager : public Component
{
private:

    // NPCの管理リスト
    std::vector<GameObject*> NPCList;
public:

    // 初期化
    void Init() override;

    // 更新
    void Update(float dt) override;

    // Navigationの設定
    void Setup(NavGridComponent* navigation);

    // NPCの数を取得
    int GetNpcCount() const;

    // NPCを取得
    GameObject* GetNpc(int index);

    // ダンスイベントを受け取ったときの処理
    void OnDanceEvent();

    // ジュークボックスイベントを受け取ったときの処理
    void OnJukeboxEvent();

    // スイッチイベントを受け取ったときの処理
    void OnSwitchEvent();

    //フリーズするイベントを受け取ったとき
    void OnFriezeEvent();

    //花火のイベントの処理
    void OnFireworkEvent();
};
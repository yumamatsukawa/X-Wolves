#include "NpcController.h"
#include "NpcManager.h"
#include "Map.h"
#include "OniCameraController.h"
#include "MissionPoint.h"
#include "MissionManager.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Core/MathUtil.h"
#include "../Engine/Behavior/pathFollowComponent.h"
#include "../Engine/Core/EventBus.h"
#include "../Engine/Behavior/NavGridComponent.h"
#include "OniController.h"
#include "Match.h"
#include "../Engine/Network/Network.h"
#include "../Engine/Render3D/MeshRenderer.h"

NpcPersonality MoveData[static_cast<int>(ActionType::Count)] // 性格による各確率の変化
{
    // Stop
    {
        ActionType::Stop,
        {
            {MoveType::Move,  ActionTrigger::Random, 0},
            {MoveType::Wait,  ActionTrigger::Random, 100},
            {MoveType::Dance, ActionTrigger::Random, 0}
        }
    },

    // Move
    {
        ActionType::Move,
        {
            {MoveType::Move,  ActionTrigger::Random, 50},
            {MoveType::Wait,  ActionTrigger::Random, 0},
            {MoveType::Dance, ActionTrigger::Random, 0}
        }
    },

    // Motion
    {
        ActionType::Motion,
        {
            {MoveType::Move,  ActionTrigger::Random, 30},
            {MoveType::Wait,  ActionTrigger::Random, 30},
            {MoveType::Dance, ActionTrigger::Random, 10}
        }
    },

    // Attack
    {
        ActionType::Attack,
        {
            {MoveType::Move,  ActionTrigger::Random, 20},
            {MoveType::Wait,  ActionTrigger::Random, 20},
            {MoveType::Dance, ActionTrigger::Random, 20}
        }
    }
};

void NpcController::Init()
{
    // 行動データの確保(全メンバを0で初期化)
    moveType = MoveType::Wait;
}

void NpcController::Update(float dt)
{
    if (Time::IsPaused()) return;

    for (int NPC_No = 0; NPC_No < npcCount; NPC_No++)
    auto* identity = GetOwner()->GetComponent<NetworkIdentityComponent>(); if (!identity) return;

    // フリーズ中の色: ホストが共有の値に書き、全員がそれを見て色を変える(値が変わった時だけ送られる)
    const std::string frozenKey = Match::GetNpcFrozenKey(identity->GetNetworkId());
    bool frozen = false;
    if (identity->HasAuthority())
    {
        frozen = (moveType == MoveType::Frieze);
        Network::SetSharedValue(frozenKey, frozen ? 1 : 0);
    }
    else
    {
        frozen = Network::GetSharedValue(frozenKey, 0) != 0;
    }
    UpdateFrozenColor(frozen);

    // 動きを決めるのはホスト(とオフライン)だけ
    if (!identity->HasAuthority()) return;

    if (shouldSetDestination)
    {
        NpcSetDestination();
    }
    else
    {
        switch (moveType)
        {
        case MoveType::Move: // 目的地に向かって移動
            NpcMove(dt);
            break;
        case MoveType::Wait: // 一定時間待機
            NpcWait(dt);
            break;
        case MoveType::Jukebox: // ジュークボックイベント
            NpcJukebox();
            break;
        case MoveType::Switch: // 停電スイッチイベント
            NpcSwitch();
            break;
        case MoveType::Frieze: // 一定時間フリーズ
            NpcFrieze(dt);
            break;
        case MoveType::Firework: //花火イベント
            NpcFirework();
            break;
        case MoveType::Dance: // ダンスイベント
            NpcDance(dt);
            break;
        }
    }
}

//目的地を設定する関数
void NpcController::NpcSetDestination()
{
    //走るか歩くかを決めるプログラム
    int random = Math::RandomRange(0, 1);
    if (random == 0)
    {
        path->SetSpeed(WALK_SPEED);
        prevSpeed = WALK_SPEED;
    }
    else
    {
        path->SetSpeed(DASH_SPEED);
        prevSpeed = DASH_SPEED;
    }
   
    if (!nav || !nav->IsBaked()) return;

    for (int i = 0; i < 20; i++)
    {
        XMFLOAT3 DestinationPos{};
        switch (destinationType)
        {
        case DestinationType::Normal:
            //範囲内でランダム内地を取得するプログラム
            DestinationPos.x = Math::RandomRange(actionData.MINMove.x, actionData.MAXMove.x);
            DestinationPos.z = Math::RandomRange(actionData.MINMove.z, actionData.MAXMove.z);
            break;
        case DestinationType::Oni:
            //鬼を視点を中心に目的地を決める
            //鬼が複数いる場合のは対応してない
            DestinationPos = OniDestination();
            break;
        case DestinationType::Player:
            //プレイヤーの周囲を目的地にする
            //鬼プレイヤーが複数いる場合のは対応してない
            DestinationPos = PlayerDestination();
            break;
        case DestinationType::Mission:
            //ミッションの周囲に移動する
            //ミッションが複数ある場合のは対応してない
            DestinationPos = MissionDestination();
            break;
        default:
            break;
        }

        if (!nav->GetGrid().IsWalkable(DestinationPos)) continue;   // 行き先を調べる

        destination = { DestinationPos.x, 0.0f, DestinationPos.z };
        path->SetTargetPosition(destination);
        shouldSetDestination = false;
        moveType = MoveType::Move;
        return;
    }
}

XMFLOAT3 NpcController::OniDestination()
{
    XMFLOAT3 DestinationPos = GetOwner()->transform.position;

    // 鬼がいなければ、今の場所にする
    GameObject* oni = GetOwner()->GetScene()->FindObject("Oni"); if (!oni) return DestinationPos;
    auto* controller = oni->GetComponent<OniController>(); if (!controller) return DestinationPos;

    XMFLOAT3 oniPos = oni->transform.position;
    XMFLOAT3 direction = controller->GetLookDirection();
    XMFLOAT3 target = {
            oniPos.x + direction.x * 10.0f,
            0,
            oniPos.z + direction.z * 10.0f
    };
    DestinationPos = target;

    // 中心の周りにランダムな目的地を決める
    return {
        Math::RandomRange(DestinationPos.x - 20.0f, DestinationPos.x + 20.0f),
        0.0f,
        Math::RandomRange(DestinationPos.z - 20.0f, DestinationPos.z + 20.0f)
    };
}

XMFLOAT3 NpcController::PlayerDestination()
{
    //このオブジェクトと同じシーンにいるプレイヤーの座標を受け取るプログラム
    Scene* scene = GetOwner()->GetScene();
    std::vector<GameObject*> players = scene->FindObjectsWithTag("Player");

    // プレイヤーがいなければ、今の場所の周りにする
    XMFLOAT3 DestinationPos = GetOwner()->transform.position;
    if (!players.empty())
    {
        const int index = Math::RandomRange(0, static_cast<int>(players.size()) - 1);
        DestinationPos = players[index]->transform.position;
    }

    // 中心の周りにランダムな目的地を決める
    return {
        Math::RandomRange(DestinationPos.x - 20.0f, DestinationPos.x + 20.0f),
        0.0f,
        Math::RandomRange(DestinationPos.z - 20.0f, DestinationPos.z + 20.0f)
    };
}

XMFLOAT3 NpcController::MissionDestination()
{
    Scene* scene = GetOwner()->GetScene();

    std::vector<GameObject*> missions = scene->FindObjectsWithTag("Mission");

    // ミッションがなければ、今の場所の周りにする
    XMFLOAT3 DestinationPos = GetOwner()->transform.position;
    if (!missions.empty())
    {
        const int index = Math::RandomRange(0, static_cast<int>(missions.size()) - 1);
        DestinationPos = missions[index]->transform.position;
    }

    // 中心の周りにランダムな目的地を決める
    return {
        Math::RandomRange(DestinationPos.x - 20.0f, DestinationPos.x + 20.0f),
        0.0f,
        Math::RandomRange(DestinationPos.z - 20.0f, DestinationPos.z + 20.0f)
    };
}

//確率による行動の関数
void NpcController::NpcWait(float dt)
{
    // 経過時間を加算
    waitTimer += dt;

    // 3秒経過したら待機終了
    if (waitTimer >= 3.0f)
    {
        //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcMove( float dt)
{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!path->HasPath() && !path->HasArrived())
    {
        NpcJump(dt);
        return;
    }

    // 目的地に到着したか確認
    if (path->HasArrived())
    {
        shouldSetDestination = true;
        //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcDance(float dt)
{

    // 経過時間を加算
    waitTimer += dt;

    //ダンスモーションを流すプログラム

    // 3秒経過したら待機終了
    if (waitTimer >= 3.0f)
    {
        //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcJump(float dt)
{
    // 経過時間を加算
    waitTimer += dt;

    // 3秒経過するまで待機
    if (waitTimer < 3.0f)
    {
        return;
    }

    // 時間をリセット
    waitTimer = 0.0f;

    // ジャンプするか抽選
    int random = Math::RandomRange(0, 99);

    if (random < 30)
    {
        // ジャンプモーションを流す
    }
}

//イベントによるの行動の関数      
void NpcController::NpcFrieze(float dt)
{
    // 経過時間を加算
    waitTimer += dt;

    //動きが止まるプログラム

    // 3秒経過したら待機終了
    if (waitTimer >= 3.0f)
    {
        //スピードを戻す
        path->SetSpeed(prevSpeed);
        //元の行動に戻す
        SetMoveType(prevMoveType);
        
    }
}

void NpcController::NpcFirework()
{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!path->HasPath() && !path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (path->HasArrived())
    {
        //花火を撃つプログラム

        //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcSwitch()

{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!path->HasPath() && !path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (path->HasArrived())
    {
        //停電スイッチを起動させるプログラム

      //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcJukebox()

{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!path->HasPath() && !path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (path->HasArrived())
    {
        //停電スイッチを起動させるプログラム

       //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::SetMoveType(MoveType type)
{
    if (type != moveType) prevMoveType = moveType;
    moveType = type;
    waitTimer = 0.0f;
    shouldSetDestination = false;
    if (type == MoveType::Frieze) path->SetSpeed(0.0f);
}

void NpcController::SetDestination(XMFLOAT3 pos)
{
    destination = pos;
    path->SetSpeed(WALK_SPEED);
    prevSpeed = WALK_SPEED;
    path->SetTargetPosition(pos);
    shouldSetDestination = false;
}

void NpcController::SetRangeOfActivity(XMFLOAT3 moveSize)
{
    actionData.MINMove.x = -moveSize.x;
    actionData.MAXMove.x =  moveSize.x;
    actionData.MINMove.z = -moveSize.z;
    actionData.MAXMove.z =  moveSize.z;
}

void NpcController::SetSpeed(float speed)
{
    //動かなくするようにするため
    if (speed == 0)
    {
        shouldSetDestination = false;
    }
    path->SetSpeed(speed);
}

//確率で行動を決める関数
void NpcController::NpcRandomAction()
{

    // NPCの性格タイプを取得し、配列の添字に変換
    int personalityIndex = static_cast<int>(actionData.NpcPersonality.ActionType);

    // 性格に対応した行動確率のデータを取得
    const auto& personality = MoveData[personalityIndex];

    // 0～99の範囲でランダムな数値を取得
    int random = Math::RandomRange(0, 99);

    // 行動確率を加算していくための変数
    int totalProbability = 0;

    // 性格に設定されている行動確率を順番に確認
    for (const auto& action : personality.Probabilities)
    {
        // ランダムで発動する行動以外は抽選対象から除外
        if (action.trigger != ActionTrigger::Random)
        {
            continue;
        }

        // 現在の行動の確率を合計に加算
        totalProbability += action.probability;

        // ランダム値が現在までの確率の合計より小さい場合
        // この行動が抽選で選ばれたことになる
        if (random < totalProbability)
        {
            // 待機時間をリセット
            waitTimer = 0.0f;

            // 抽選で選ばれた行動タイプを設定
            moveType = action.MoveType;

            // 選ばれた行動に応じて処理を切り替える
            switch (moveType)
            {
            case MoveType::Move: // 移動状態にする
                shouldSetDestination = true;
                break;
            case MoveType::Wait: // 待機行動にする
                shouldSetDestination = false;
                break;
            case MoveType::Dance: // ダンス行動にする
                shouldSetDestination = false;
                break;
            default: // その他の行動の場合は何もしない
                break;
            }

            // 行動が決定したので抽選処理を終了
            break;
        }
    }
}

bool NpcController::CheckGrounded(GameObject* npc)
{
    // NPCの現在位置
    XMFLOAT3 position = npc->transform.position;

    // NPCの足元から少し下にずらす
    XMFLOAT3 origin = {
        position.x,
        position.y - 0.5f,
        position.z
    };

    // 下方向
    XMFLOAT3 direction = { 0.0f, -1.0f, 0.0f };

    // 判定結果を受け取る変数
    RaycastHit hit;

    // 地面との衝突判定
    if (Physics::Raycast(origin, direction, 0.2f,
        hit, "Ground", QueryTriggers::Ignore))
    {
        return true;
    }

    return false;
    // 目的地に到着したか確認
    if (path->HasArrived())
    {
        //花火を撃つプログラム

        //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcSwitch()

{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!path->HasPath() && !path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (path->HasArrived())
    {
        //停電スイッチを起動させるプログラム

      //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcJukebox()

{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!path->HasPath() && !path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (path->HasArrived())
    {
        //停電スイッチを起動させるプログラム

       //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::SetMoveType(MoveType type)
{
    if (type != moveType) prevMoveType = moveType;
    moveType = type;
    waitTimer = 0.0f;
    shouldSetDestination = false;
    if (type == MoveType::Frieze) path->SetSpeed(0.0f);
}

void NpcController::SetDestination(XMFLOAT3 pos)
{
    destination = pos;
    path->SetSpeed(WALK_SPEED);
    prevSpeed = WALK_SPEED;
    path->SetTargetPosition(pos);
    shouldSetDestination = false;
}

void NpcController::SetRangeOfActivity(XMFLOAT3 moveSize)
{
    actionData.MINMove.x = -moveSize.x;
    actionData.MAXMove.x =  moveSize.x;
    actionData.MINMove.z = -moveSize.z;
    actionData.MAXMove.z =  moveSize.z;
}

void NpcController::SetSpeed(float speed)
{
    //動かなくするようにするため
    if (speed == 0)
    {
        shouldSetDestination = false;
    }
    path->SetSpeed(speed);
}

//確率で行動を決める関数
void NpcController::NpcRandomAction()
{

    // NPCの性格タイプを取得し、配列の添字に変換
    int personalityIndex = static_cast<int>(actionData.NpcPersonality.ActionType);

    // 性格に対応した行動確率のデータを取得
    const auto& personality = MoveData[personalityIndex];

    // 0～99の範囲でランダムな数値を取得
    int random = Math::RandomRange(0, 99);

    // 行動確率を加算していくための変数
    int totalProbability = 0;

    // 性格に設定されている行動確率を順番に確認
    for (const auto& action : personality.Probabilities)
    {
        // ランダムで発動する行動以外は抽選対象から除外
        if (action.trigger != ActionTrigger::Random)
        {
            continue;
        }

        // 現在の行動の確率を合計に加算
        totalProbability += action.probability;

        // ランダム値が現在までの確率の合計より小さい場合
        // この行動が抽選で選ばれたことになる
        if (random < totalProbability)
        {
            // 待機時間をリセット
            waitTimer = 0.0f;

            // 抽選で選ばれた行動タイプを設定
            moveType = action.MoveType;

            // 選ばれた行動に応じて処理を切り替える
            switch (moveType)
            {
            case MoveType::Move: // 移動状態にする
                shouldSetDestination = true;
                break;
            case MoveType::Wait: // 待機行動にする
                shouldSetDestination = false;
                break;
            case MoveType::Dance: // ダンス行動にする
                shouldSetDestination = false;
                break;
            default: // その他の行動の場合は何もしない
                break;
            }

            // 行動が決定したので抽選処理を終了
            break;
        }
    }
}

void NpcController::UpdateFrozenColor(bool frozen)
{
    auto* renderer = GetOwner()->GetComponent<MeshRenderer>(); if (!renderer) return;

    // 最初に、元の色を覚えておく
    if (!colorSaved)
    {
        originalColor = renderer->GetColor();
        colorSaved = true;
    }

    if (frozen == showingFrozen) return;
    showingFrozen = frozen;

    if (frozen) renderer->SetColor(0.0f, 1.0f, 1.0f, 1.0f);
    else renderer->SetColor(originalColor.x, originalColor.y, originalColor.z, originalColor.w);
}
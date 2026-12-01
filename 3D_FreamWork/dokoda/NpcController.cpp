#include "NpcController.h"
#include"NpcManager.h"
#include"Map.h"
#include "OniController.h"
#include"MissionPoint.h"
#include "MissionManager.h"
#include"../Engine/Core/Scene.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Core/MathUtil.h"
#include"../Engine/Behavior/PathFollowComponent.h"
#include"../Engine/Core/EventBus.h"

std::vector<GameObject*> MissionPoints;
//目的地のパターンの初期人数
int DestinationTypeMaxNumber[static_cast<int>(DestinationType::Count)] =
{
    10, // Normal
    10, // Oni
    20, // Player
    10  // Mission
}; 
NpcPersonality MoveData[static_cast<int>(ActionType::Count)] // 性格による各確率の変化
{
    // Stop
    {
        ActionType::Stop,
        {
            {MoveType::Move,          ActionTrigger::Random, 0},
            {MoveType::Wait,          ActionTrigger::Random, 100},
            {MoveType::Dance,         ActionTrigger::Random, 0}
        }
    },

    // Move
    {
        ActionType::Move,
        {
            {MoveType::Move,          ActionTrigger::Random, 50},
            {MoveType::Wait,          ActionTrigger::Random, 0},
            {MoveType::Dance,         ActionTrigger::Random, 0}
        }
    },

    // Motion
    {
        ActionType::Motion,
        {
            {MoveType::Move,          ActionTrigger::Random, 30},
            {MoveType::Wait,          ActionTrigger::Random, 30},
            {MoveType::Dance,         ActionTrigger::Random, 10}
        }
    },

    // Attack
    {
        ActionType::Attack,
        {
            {MoveType::Move,          ActionTrigger::Random, 20},
            {MoveType::Wait,          ActionTrigger::Random, 20},
            {MoveType::Dance,         ActionTrigger::Random, 20}
        }
    }
};
void NpcController::Init()
{
            // 行動データの確保(全メンバを0で初期化)
            ActionData = new NpcAction{};
            DestinationType = DestinationType::Normal;
            Destination = { 0.0f, 0.0f, 0.0f };
            Movetype = MoveType::Wait;
            Path = this->GetOwner()->AddComponent<PathFollowComponent>();
            Path->SetPlane(MovePlane::XZ);
            Path->SetNavigation(nav);
            Path->SetSpeed(NpcWalkSpeed);
  
}

void NpcController::Update(float dt)
{
    if (Time::IsPaused()) return;

        if (IsMoving)
        {
            NpcSetDestination();
        }
        else
        {
            
            switch (Movetype)
            {
            case MoveType::Move:
                // 目的地に向かって移動
                NpcMove( dt);
                break;

            case MoveType::Wait:
                // 一定時間待機
                NpcWait( dt);
                break;

            case MoveType::Jukebox:
                // ジュークボック操作
                NpcJukebox();
                break;

            case MoveType::Switch:
                // 停電スイッチ操作
                NpcSwitch();
                break;
            case MoveType::Frieze:
                // 一定時間フリーズ
                NpcFrieze(dt);
                break;
            case MoveType::Firework:
                //花火操作
                NpcFirework();
                break;
            case MoveType::Dance:
                // ダンス
                NpcDance( dt);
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
        Path->SetSpeed(NpcWalkSpeed);
        PreviousSpeed = NpcWalkSpeed;
    }
    else
    {
        Path->SetSpeed(NpcDashSpeed);
        PreviousSpeed = NpcDashSpeed;
    }
   
    while (true)
    {
        XMFLOAT3 DestinationPos = { 0,0,0 };
        switch (DestinationType)
        {
        case DestinationType::Normal:
            //範囲内でランダム内地を取得するプログラム
            DestinationPos.x = Math::RandomRange(ActionData->MINMove.x, ActionData->MAXMove.x);
            DestinationPos.z = Math::RandomRange(ActionData->MINMove.z, ActionData->MAXMove.z);
            break;
        case DestinationType::Oni:
            //鬼を視点を中心に目的地を決める
            //鬼が複数いる場合のは対応してない
            DestinationPos=OniDestination();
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


        //ここに建物の位置とサイズを取得する処理を追加する必要があります。
        // (建物の判定は未実装。今は位置とサイズを0にして呼んでいる)

        // 目的地が建物と重なっていないかチェック
        if (CheckDestination({ DestinationPos.x, 0.0f, DestinationPos.z }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }))
        {
            Destination = { DestinationPos.x, 0.0f, DestinationPos.z };
            Path->SetTargetPosition(
                Destination
            );

            IsMoving = false;
            Movetype = MoveType::Move;
        }
    }
   

}

XMFLOAT3 NpcController::OniDestination()
{
    XMFLOAT3 DestinationPos = { 0,0,0 };
    //このオブジェクトと同じシーンにいる鬼のカメラの方向を受け取るプログラム
    Scene* scene = GetOwner()->GetScene();
    GameObject* oni = scene->FindObject("Oni");
    OniController* controller = oni->GetComponent<OniController>();
    XMFLOAT3 oniPos = oni->transform.position;
    XMFLOAT3 direction = controller->GetLookDirection();

    XMFLOAT3 target = {
        oniPos.x + direction.x * 10.0f,
        0,
        oniPos.z + direction.z * 10.0f
    };
    XMFLOAT3 target = {
     oniPos.x + direction.x * 10.0f,
     0,
    oniPos.z + direction.z * 10.0f
    };

    // targetを中心にランダムな目的地を決める
    DestinationPos.x = Math::RandomRange(
        target.x - 20,
        target.x + 20
    );

    DestinationPos.z = Math::RandomRange(
        target.z - 20,
        target.z + 20
    );
    return DestinationPos;
}

XMFLOAT3 NpcController::PlayerDestination()

{
    XMFLOAT3 DestinationPos = { 0,0,0 };
    //このオブジェクトと同じシーンにいるプレイヤーの座標を受け取るプログラム
    Scene* scene = GetOwner()->GetScene();
    GameObject* player = scene->FindObject("Player");
    DestinationPos = player->transform.position;
    // プレイヤーを中心にランダムな目的地を決める
    DestinationPos.x = Math::RandomRange(
        DestinationPos.x - 20,
        DestinationPos.x + 20
    );

    DestinationPos.z = Math::RandomRange(
        DestinationPos.z - 20,
        DestinationPos.z + 20
    );
    return DestinationPos;
}

XMFLOAT3 NpcController::MissionDestination()
{
    XMFLOAT3 DestinationPos = { 0,0,0 };
    Scene* scene = GetOwner()->GetScene();

    // ミッションオブジェクトを取得
    GameObject* mission = scene->FindObject("Mission");

    // ミッションの位置を取得
    if (mission)
    {
        DestinationPos = mission->transform.position;
    }
    // プレイヤーを中心にランダムな目的地を決める
    DestinationPos.x = Math::RandomRange(
        DestinationPos.x - 20,
        DestinationPos.x + 20
    );

    DestinationPos.z = Math::RandomRange(
        DestinationPos.z - 20,
        DestinationPos.z + 20
    );
    return DestinationPos;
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
    if (!Path->HasPath() && !Path->HasArrived())
    {
        NpcJump(dt);
        return;
    }

    // 目的地に到着したか確認
    if (Path->HasArrived())
    {

        IsMoving = true;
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
        Jump = true;
    }
    else
    {
        Jump = false;
    }

    // ジャンプしない場合は終了
    if (!Jump)
    {
        return;
    }

    // ジャンプモーションを流す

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
        Path->SetSpeed(PreviousSpeed);
        //元の行動に戻す
        Movetype = PreviousMovetype;
        
    }
}

void NpcController::NpcFirework()
{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!Path->HasPath() && !Path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (Path->HasArrived())
    {
        //花火を撃つプログラム

        //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcSwitch()

{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!Path->HasPath() && !Path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (Path->HasArrived())
    {
        //停電スイッチを起動させるプログラム

      //次の行動をランダムに決める
        NpcRandomAction();
    }
}

void NpcController::NpcJukebox()

{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!Path->HasPath() && !Path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (Path->HasArrived())
    {
        //停電スイッチを起動させるプログラム

       //次の行動をランダムに決める
        NpcRandomAction();
    }
}

//Set系の関数
void NpcController::Setup(NavGridComponent* navigation)
{
      nav = navigation;

      // AddComponentの中でInitが先に呼ばれるので、生成済みのNPCにもここで格子を渡す
      
      Path->SetNavigation(nav);
     
}

void NpcController::SetMoveType(MoveType type)
{
    PreviousMovetype = Movetype;
    Movetype = type;
}

void NpcController::SetDestination(XMFLOAT3 pos)
{
    Destination = pos;
    IsMoving = false;
}

void NpcController::SetRangeOfActivity(float MINMoveX,float MAXMoveX,
                                       float MINMoveZ,float MAXMoveZ)
{
    ActionData->MINMove.x = MINMoveX;
    ActionData->MAXMove.x = MAXMoveX;
    ActionData->MINMove.z = MINMoveZ;
    ActionData->MAXMove.z = MAXMoveZ;
}

void NpcController::SetSpeed(float speed)
{
    //動かなくするようにするため
    if (speed == 0)
    {
        IsMoving = false;
    }
    Path->SetSpeed(speed);
}

//確率で行動を決める関数
void NpcController::NpcRandomAction()
{

    // NPCの性格タイプを取得し、配列の添字に変換
    int personalityIndex = static_cast<int>(ActionData->NpcPersonality.ActionType);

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
            Movetype = action.MoveType;

            // 選ばれた行動に応じて処理を切り替える
            switch (Movetype)
            {
            case MoveType::Move:
                // 移動状態にする
                IsMoving = true;
                break;

            case MoveType::Wait:
                // 待機行動にする
                break;

            case MoveType::Dance:
                // ダンス行動にする
                break;

            default:
                // その他の行動の場合は何もしない
                break;
            }

            // 行動が決定したので抽選処理を終了
            break;
        }
    }

}

//建物と重なってないかチェックする関数
bool NpcController::CheckDestination(
    const XMFLOAT3& destination,
    const XMFLOAT3& buildingPosition,
    const XMFLOAT3& buildingSize)
{
    float halfWidth = buildingSize.x / 2.0f;
    float halfHeight = buildingSize.y / 2.0f;

    if (destination.x >= buildingPosition.x - halfWidth &&
        destination.x <= buildingPosition.x + halfWidth &&
        destination.y >= buildingPosition.y - halfHeight &&
        destination.y <= buildingPosition.y + halfHeight)
    {
        return false; // 建物と重なっている
    }

    return true; // 移動可能
}


                        
#include "NpcController.h"
#include"Map.h"
#include"MissionPoint.h"
#include"../Engine/Core/Scene.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Physics/RigidbodyComponent.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Core/MathUtil.h"
<<<<<<< Updated upstream
#include"../Engine/Behavior/PathFollowComponent.h"
#include"../Engine/Core/EventBus.h"
=======
#include "../Engine/Behavior/pathFollowComponent.h"
#include "../Engine/Core/EventBus.h"
#include "../Engine/Behavior/NavGridComponent.h"
#include "OniController.h"
#include "Match.h"
#include "../Engine/Network/Network.h"
#include "../Engine/Render3D/MeshRenderer.h"
>>>>>>> Stashed changes

std::vector<GameObject*> MissionPoints;

NpcPersonality MoveData[static_cast<int>(ActionType::Count)]//性格による各確率の変化
{
    // Stop
    {
        ActionType::Stop,
        {
            {MoveType::Move, 0},
            {MoveType::Wait, 100},
            {MoveType::SpecialAction, 0},
            {MoveType::Dance, 0}
        }
    },
    // Move
    {
        ActionType::Move,
        {
            {MoveType::Move, 50},
            {MoveType::Wait, 0},
            {MoveType::SpecialAction, 0},
            {MoveType::Dance, 0}
        }
    },
    // Motion
    {
        ActionType::Motion,
        {
            {MoveType::Move, 30},
            {MoveType::Wait, 30},
            {MoveType::SpecialAction, 10},
            {MoveType::Dance, 10}
        }
    },
    // Attack
    {
        ActionType::Attack,
        {
            {MoveType::Move, 20},
            {MoveType::Wait, 20},
            {MoveType::SpecialAction, 30},
            {MoveType::Dance, 20}
        }
    }
};

void NpcController::Init()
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
    
    for (int i = 0; i < static_cast<int>(NpcType::Count); i++)
    {
        for (int j = 0; j < NPC_MAX / static_cast<int>(NpcType::Count); j++)
        {
            NpcType type = static_cast<NpcType>(i);
            NPC[npcCount] = new NpcData();
            XMFLOAT3 pos;

            // 行動データの確保(全メンバを0で初期化)
            NPC[npcCount]->ActionData = new NpcAction{};

            //行動できるエリアの受け取るプログラムが必要
            // 移動範囲(Navigationの格子 -50〜50 の内側)
            NPC[npcCount]->ActionData->MINMove = { -45.0f, 0.0f, -45.0f };
            NPC[npcCount]->ActionData->MAXMove = { 45.0f, 0.0f, 45.0f };

          
            while (true)
            {
                float x = Math::RandomRange(NPC[npcCount]->ActionData->MINMove.x, NPC[npcCount]->ActionData->MAXMove.x);
                float z = Math::RandomRange(NPC[npcCount]->ActionData->MINMove.z, NPC[npcCount]->ActionData->MAXMove.z);
                //ここに建物の位置とサイズを取得する処理を追加する必要があります。

            // 目的地が建物と重なっていないかチェック
                if (CheckDestination({ x, 0.0f, z }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }))
                {
                    pos = { x, 1.0f, z };
                    break;
                }
            }
			NPC[npcCount]->object = CreateNpc(*GetOwner()->GetScene(), type, pos);
            NPC[npcCount]->Npctype = type;
            NPC[npcCount]->Destination = { 0.0f, 0.0f, 0.0f };
            NPC[npcCount]->Movetype = MoveType::Wait;
            NPC[npcCount]->Path = NPC[npcCount]->object->AddComponent<PathFollowComponent>();
            NPC[npcCount]->Path->SetPlane(MovePlane::XZ);
            NPC[npcCount]->Path->SetNavigation(nav);
            NPC[npcCount]->Path->SetSpeed(NpcWalkSpeed);

			npcCount++;
               
            
        }
    }
}

void NpcController::Update(float dt)
{
    if (Time::IsPaused()) return;

<<<<<<< Updated upstream

    for (int NPC_No = 0; NPC_No < npcCount; NPC_No++)
=======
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
>>>>>>> Stashed changes
    {
        //着地確認
        NPC[NPC_No]->IsGrounded = CheckGrounded(NPC[NPC_No]->object);

        if (NPC[NPC_No]->IsMoving)
        {
            NpcSetDestination(NPC_No);
        }
        else
        {
            
            switch (NPC[NPC_No]->Movetype)
            {
            case MoveType::Move:
                // 目的地に向かって移動
                NpcMove(NPC_No, dt);
                NpcJump(NPC_No, dt);
                break;

            case MoveType::Wait:
                // 一定時間待機
                NpcWait(NPC_No, dt);
                NpcJump(NPC_No, dt);
                break;

            case MoveType::SpecialAction:
                // 特殊行動
                NpcSpecialAction(NPC_No, dt);
                break;

            case MoveType::Dance:
                // ダンス
                NpcDance(NPC_No, dt);
                break;
            }
        }
    }
}

void NpcController::NpcSetDestination(int NPC_No)
{
    int random = Math::RandomRange(0, 1);
    if (random==0)
    {
        NPC[NPC_No]->Path->SetSpeed(NpcWalkSpeed);
    }
    else
    {
        NPC[NPC_No]->Path->SetSpeed(NpcDashSpeed);
    }
    random = Math::RandomRange(0, 1);

    if (NPC[NPC_No]->Movetype == MoveType::SpecialAction)
    {
        // ポイントが存在するか確認
        if (MissionPoints.empty())
        {
            // ポイントが無い時は、その場で特殊行動する(IsMovingのままだと止まり続ける)
            NPC[NPC_No]->IsMoving = false;
            return;
        }

        // ランダムにポイントを選択
        int index = Math::RandomRange(
            0,
            static_cast<int>(MissionPoints.size()) - 1
        );

        // 選択したポイントの座標を取得
        XMFLOAT3 pos = MissionPoints[index]->transform.position;

        // NPCの目的地に設定
        NPC[NPC_No]->Destination = pos;

        NPC[NPC_No]->Path->SetTargetPosition(
            NPC[NPC_No]->Destination
        );

        NPC[NPC_No]->IsMoving = false;
        NPC[NPC_No]->Movetype = MoveType::Move;
    }
    else if (NPC[NPC_No]->Movetype == MoveType::Move)
    {
        float x = Math::RandomRange(NPC[NPC_No]->ActionData->MINMove.x, NPC[NPC_No]->ActionData->MAXMove.x);
        float z = Math::RandomRange(NPC[NPC_No]->ActionData->MINMove.z, NPC[NPC_No]->ActionData->MAXMove.z);
        
       
        //ここに建物の位置とサイズを取得する処理を追加する必要があります。
        // (建物の判定は未実装。今は位置とサイズを0にして呼んでいる)

    // 目的地が建物と重なっていないかチェック
        if (CheckDestination({ x, 0.0f, z }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }))
        {
            NPC[NPC_No]->Destination = { x, 0.0f, z };
            NPC[NPC_No]->Path->SetTargetPosition(
                NPC[NPC_No]->Destination
            );

            NPC[NPC_No]->IsMoving = false;
            NPC[NPC_No]->Movetype = MoveType::Move;
        }
    }
   
	
}

void NpcController::NpcWait(int NPC_No, float dt)
{
    
    // 経過時間を加算
    NPC[NPC_No]->waitTimer += dt;

    // 3秒経過したら待機終了
    if (NPC[NPC_No]->waitTimer >= 3.0f)
    {
        int personalityIndex = static_cast<int>(ActionType::Motion);

        const auto& personality = MoveData[personalityIndex];

        int random = Math::RandomRange(0, 99);
        int totalProbability = 0;

        for (const auto& action : personality.Probabilities)
        {
            totalProbability += action.probability;

            if (random < totalProbability)
            {
                switch (action.MoveType)
                {
                    case MoveType::Move:
                        NPC[NPC_No]->IsMoving = true;
                    break;
                    case MoveType::Wait:
                    break;
                    case MoveType::SpecialAction:
                        NPC[NPC_No]->IsSpecialArea = true;
                        NPC[NPC_No]->IsMoving = true;
                    break;
                    case MoveType::Dance:
					break;
                default:
                    break;
                }
				NPC[NPC_No]->waitTimer = 0.0f; // タイマーをリセット
                NPC[NPC_No]->Movetype = action.MoveType;
                break;
            }
        }
    }
}

void NpcController::NpcMove(int NPC_No, float dt)
{
    // 経路が見つかっているか確認(到着すると経路は消えるので、到着した時は先へ進む)
    if (!NPC[NPC_No]->Path->HasPath() && !NPC[NPC_No]->Path->HasArrived())
    {
        return;
    }

    // 目的地に到着したか確認
    if (NPC[NPC_No]->Path->HasArrived())
    {
        if (NPC[NPC_No]->IsSpecialArea)
        {
            NPC[NPC_No]->Movetype = MoveType::SpecialAction;
        }
        else
        {

            int personalityIndex = static_cast<int>(ActionType::Motion);

            const auto& personality = MoveData[personalityIndex];

            int random = Math::RandomRange(0, 99);
            int totalProbability = 0;

            for (const auto& action : personality.Probabilities)
            {
                totalProbability += action.probability;

                if (random < totalProbability)
                {
                    switch (action.MoveType)
                    {
                    case MoveType::Move:
                        NPC[NPC_No]->IsMoving = true;
                        break;
                    case MoveType::Wait:
                        break;
                    case MoveType::SpecialAction:
                        NPC[NPC_No]->IsSpecialArea = true;
                        NPC[NPC_No]->IsMoving = true;
                        break;
                    case MoveType::Dance:
                        break;
                    default:
                        break;
                    }
                    NPC[NPC_No]->waitTimer = 0.0f; // タイマーをリセット
                    NPC[NPC_No]->Movetype = action.MoveType;
                    break;
                }
            }
        }
    }
}

void NpcController::NpcSpecialAction(int NPC_No, float dt)
{
    // 経過時間を加算
    NPC[NPC_No]->waitTimer += dt;

    //特殊モーションを流すプログラム

    // 3秒経過したら待機終了
    if (NPC[NPC_No]->waitTimer >= 3.0f)
    {
        int personalityIndex = static_cast<int>(ActionType::Motion);

        const auto& personality = MoveData[personalityIndex];

        int random = Math::RandomRange(0, 99);
        int totalProbability = 0;

        for (const auto& action : personality.Probabilities)
        {
            
            totalProbability += action.probability;

            if (random < totalProbability)
            {
                NPC[NPC_No]->waitTimer = 0.0f; // タイマーをリセット
                NPC[NPC_No]->IsSpecialArea = false;
                switch (action.MoveType)
                {
                case MoveType::Move:
                    NPC[NPC_No]->IsMoving = true;
                    break;
                case MoveType::Wait:
                    break;
                case MoveType::SpecialAction:
                    NPC[NPC_No]->IsSpecialArea = true;
                    NPC[NPC_No]->IsMoving = true;
                    break;
                case MoveType::Dance:
                    break;
                default:
                    break;
                }
                
                NPC[NPC_No]->Movetype = action.MoveType;
                break;
            }
        }
    }
}

void NpcController::NpcDance(int NPC_No, float dt)
{

    // 経過時間を加算
    NPC[NPC_No]->waitTimer += dt;

    //ダンスモーションを流すプログラム

    // 3秒経過したら待機終了
    if (NPC[NPC_No]->waitTimer >= 3.0f)
    {
        int personalityIndex = static_cast<int>(ActionType::Motion);

        const auto& personality = MoveData[personalityIndex];

        int random = Math::RandomRange(0, 99);
        int totalProbability = 0;

        for (const auto& action : personality.Probabilities)
        {

            totalProbability += action.probability;

            if (random < totalProbability)
            {
                NPC[NPC_No]->waitTimer = 0.0f; // タイマーをリセット
                switch (action.MoveType)
                {
                case MoveType::Move:
                    NPC[NPC_No]->IsMoving = true;
                    break;
                case MoveType::Wait:
                    break;
                case MoveType::SpecialAction:
                    NPC[NPC_No]->IsSpecialArea = true;
                    NPC[NPC_No]->IsMoving = true;
                    break;
                case MoveType::Dance:
                    break;
                default:
                    break;
                }

                NPC[NPC_No]->Movetype = action.MoveType;
                break;
            }
        }
    }
}

void NpcController::OnDanceEvent()
{
    for (int i = 0; i < npcCount; i++)
    {
        NPC[i]->Movetype = MoveType::Dance;
    }
}

void NpcController::OnJukeboxEvent()
{
    XMFLOAT3 jukebox= { 0,0,0 };

    //ジュークボックスの位置を受け取る

    std::vector<int> candidates;

    for (int i = 0; i < npcCount; i++)
    {
        // 待機中のNPCだけ対象
        if (NPC[i]->Movetype != MoveType::Wait)
            continue;

        // 候補に追加
        candidates.push_back(i);
    }

    // 候補が存在する場合
    if (!candidates.empty())
    {
        int randomIndex = rand() % candidates.size();
        int selectedNPC = candidates[randomIndex];

        NPC[selectedNPC]->Destination = jukebox;
        NPC[selectedNPC]->Movetype = MoveType::SpecialAction;
        NPC[selectedNPC]->IsMoving = true;
    }
}

void NpcController::OnSwitchEvent()
{
    XMFLOAT3 switchPosition = { 0,0,0 };

    //スイッチの位置を受け取る

    std::vector<int> candidates;

    for (int i = 0; i < npcCount; i++)
    {
        candidates.push_back(i);
    }

    if (!candidates.empty())
    {
        int randomIndex = rand() % candidates.size();
        int selectedNPC = candidates[randomIndex];

        NPC[selectedNPC]->Destination = switchPosition;
        NPC[selectedNPC]->Movetype = MoveType::SpecialAction;
        NPC[selectedNPC]->IsMoving = true;
    }
}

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

void NpcController::Setup(NavGridComponent* navigation)
{
      nav = navigation;

      // AddComponentの中でInitが先に呼ばれるので、生成済みのNPCにもここで格子を渡す
      for (int i = 0; i < npcCount; i++)
      {
          NPC[i]->Path->SetNavigation(nav);
      }
}

void NpcController::NpcJump(int NPC_No, float dt)
{
    // 地面にいない場合はジャンプできない
    if (!NPC[NPC_No]->IsGrounded)
    {
        return;
    }

    // Rigidbodyを取得
    RigidbodyComponent* rb =
        NPC[NPC_No]->object->GetComponent<RigidbodyComponent>();

    if (rb == nullptr)
    {
        return;
    }

    // 抽選までの時間を減らす
    NPC[NPC_No]->JumpTimer -= dt;

    if (NPC[NPC_No]->JumpTimer > 0.0f)
    {
        return;
    }

    // 次の抽選まで3～8秒待つ
    NPC[NPC_No]->JumpTimer = Math::RandomRange(3.0f, 8.0f);

    // 30%の確率でジャンプ
    int random = Math::RandomRange(0, 99);

    if (random < 30)
    {
        // 上方向にジャンプ
        rb->SetVelocity({
            0.0f,
            NPC[NPC_No]->JumpPower,
            0.0f
            });

        NPC[NPC_No]->IsGrounded = false;
        NPC[NPC_No]->IsJumping = true;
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

<<<<<<< Updated upstream
    return false;
=======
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
>>>>>>> Stashed changes
}
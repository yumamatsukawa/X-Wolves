#pragma once
class Scene;
class GameObject;
class NavGridComponent;

#include <DirectXMath.h>
using namespace DirectX;
enum class NpcType
{
    Zombie,//ゾンビ
    Vampire,//ヴァンパイア
    Ghost,//ゴースト
    Witch,//魔女
    Reaper,//死神

	Count
};

enum class MoveType
{
    Move,            // 移動
    Wait,            // 待機
    Switch,          //停電スイッチイベント行動
    Jukebox,         //ジュークボックスイベント行動
    Frieze,          //フリーズ
    Firework,       //花火イベント行動
    Dance,           // ダンス
    Count
};
enum class ActionType
{
    Stop,
    Move,
    Motion,
    Attack,

    Count
}; 
enum class DestinationType//どこの目的地に行きやすいかの性格
{
    Normal,
    Oni,
    Player,
    Mission,
    
    Count
};

enum class ActionTrigger
{
    Random,  // ランダム抽選で発動
    Event    // イベント発生時に発動
};
struct ActionProbability //行動確率を保持する変数
{
	MoveType MoveType;        // NPCの行動タイプを保持する変数
    ActionTrigger trigger;    // イベントか確率など発動条件を保持する変数
	int probability;          // NPCの行動確率を保持する変数
};
struct NpcPersonality//NPCの性格を保持する変数
{
	ActionType ActionType; // NPCの行動タイプを保持する変数
	ActionProbability Probabilities[static_cast<int>(MoveType::Count)];// NPCの行動確率を保持する配列
};
struct NpcAction
{
	NpcPersonality NpcPersonality; //NPCの性格を保持する変数
    XMFLOAT3 MAXMove;//NPCの移動範囲の最大値を保持する変数
    XMFLOAT3 MINMove;//NPCの移動範囲の最小値を保持する変数
};
GameObject* CreateNpc(Scene& scene, NpcType type, XMFLOAT3 pos, NavGridComponent* nav);
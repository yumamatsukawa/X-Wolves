#pragma once
#include <DirectXMath.h>
using namespace DirectX;
class Scene;
class GameObject;
enum class UniqueNpcType
{

    ZombieDog,//ゾンビ犬
    Witch,//魔女（通常の魔女とは色違いを想定）
    Vampire,//ドラキュラ
    Reaper,//死神（通常の死神とは色違いを想定）
    Werewolf,//狼男
    Necromancer,//ネクロマンサー（色違いの魔女を想定）
    CryingChild,//泣いている子供（泣き止んだ子供）
    GhostA,//幽霊A（ゴーストの色違いを想定）
    GhostB,//幽霊B（ゴーストの色違いを想定）
    CursedDoll,//呪いの人形（呪いの人形（カツラなし））"
    Count
};
enum class ColorType
{
    Red,
    Blue,
    Green,
    Yellow,

    Count
};

GameObject* CreateUniqueNpc(Scene& scene, UniqueNpcType type, XMFLOAT3 pos);
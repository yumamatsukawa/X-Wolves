#include "NpcSpawner.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "NpcManager.h"

GameObject* CreateNpcSpawner(Scene& scene, NavGridComponent* navigation)
{
    GameObject* npcSpawner = scene.CreateObject("NpcSpawner");
    // 敵の出現と、追いかける相手・壁を避けるための格子
    npcSpawner->AddComponent<NpcManager>(navigation);
    return npcSpawner;
}
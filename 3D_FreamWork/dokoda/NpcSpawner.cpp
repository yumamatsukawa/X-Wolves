#include "NpcSpawner.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "NpcController.h"
#include"NpcManager.h"

NpcManager* CreateNpcSpawner(Scene& scene, NavGridComponent* navigation)
{
    GameObject* obj = scene.CreateObject("NpcSpawner");
    // “G‚ÌoŒ»‚ÆA’Ç‚¢‚©‚¯‚é‘ŠèE•Ç‚ğ”ğ‚¯‚é‚½‚ß‚ÌŠiq
    NpcManager* npcManager = obj->AddComponent<NpcManager>();
    return npcManager;
}
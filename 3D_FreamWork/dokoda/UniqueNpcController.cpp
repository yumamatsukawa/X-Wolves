#include"UniqueNpcController.h"
#include"../Engine/Core/EventBus.h"

void UniqueNpcController::Init()
{
    switch (Npctype)
    {
    case UniqueNpcType::ZombieDog:
        break;
    case UniqueNpcType::Witch:
        break;
    case UniqueNpcType::Vampire:
        // ヴァンパイアイベント
        EventBus::Get().Subscribe("Vampire", [this]() {
            VampireLight();
            });
        break;
    case UniqueNpcType::Reaper:
        break;
    case UniqueNpcType::Werewolf:
        break;
    case UniqueNpcType::Necromancer:
        break;
    case UniqueNpcType::CryingChild:
        break;
    case UniqueNpcType::GhostA:
        break;
    case UniqueNpcType::GhostB:
        break;
    case UniqueNpcType::CursedDoll:
        break;
    case UniqueNpcType::Count:
        break;
    default:
        break;
    }
   

}
void UniqueNpcController::Update(float dt)
{

}

void  UniqueNpcController::VampireLight()
{
    this->GetOwner()->Destroy();
}
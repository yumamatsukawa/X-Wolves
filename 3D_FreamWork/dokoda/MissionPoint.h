#pragma once
#include "../Engine/Core/Transform.h"

class Scene;
class GameObject;
class MissionManager;

// ミッション地点を作る。座標と半径は Missions.csv(PosX/PosY/PosZ/Radius)から読む
// managerはクリアを知らせる相手(ホストと1人で遊ぶ時だけ。他は nullptr)
GameObject* CreateMissionPoint(Scene& scene, int missionId, MissionManager* manager = nullptr);

// Missions.csv の全部の行のミッション地点を作る(ホストもクライアントも同じように置く)
void CreateMissionPoints(Scene& scene, MissionManager* manager);

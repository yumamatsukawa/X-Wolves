#pragma once

class Scene;
class GameObject;

struct NetworkSpawnInfo;

// 逃走者を作る(Network::Spawn のプレハブ。持ち主が自分の時だけ、カメラと入力が付く)
GameObject* CreatePlayer(Scene& scene, const NetworkSpawnInfo& info);
void UpdatePlayer(GameObject* player, GameObject* cameraObj, float dt);
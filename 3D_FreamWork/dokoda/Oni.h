#pragma once
class Scene;
class GameObject;
struct NetworkSpawnInfo;

// 鬼を作る(Network::Spawn のプレハブ。持ち主が自分の時だけ、カメラと入力が付く)
GameObject* CreateOni(Scene& scene, const NetworkSpawnInfo& info);

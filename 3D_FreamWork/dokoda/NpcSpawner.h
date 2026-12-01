#pragma once

class Scene;
class GameObject;
class NpcController;
class NpcManager;
class NavGridComponent;

// 敵の出現役を作る(出現した敵は、navigationの格子で壁を避けながらtargetを追いかける)
NpcManager* CreateNpcSpawner(Scene& scene,NavGridComponent* navigation);

#pragma once

class Scene;
class GameObject;
class NavGridComponent;

// 敵の出現役を作る(出現した敵は、navigationの格子で壁を避けながらtargetを追いかける)
GameObject* CreateNpcSpawner(Scene& scene,NavGridComponent* navigation);

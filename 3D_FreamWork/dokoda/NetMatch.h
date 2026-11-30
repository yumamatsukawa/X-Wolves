#pragma once

class Scene;
class GameObject;

// 対戦の管理役を作る(地面など、出現する物が使う固定物を置いた後で呼ぶ)
GameObject* CreateNetMatch(Scene& scene);

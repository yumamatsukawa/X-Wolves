#pragma once

class Scene;
class GameObject;

// 対戦の状態を知らせる役を作る(managerObjectは CreateManagerObject で作った物。ホストと1人で遊ぶ時だけ呼ぶ)
GameObject* CreateMatchState(Scene& scene, GameObject* managerObject);

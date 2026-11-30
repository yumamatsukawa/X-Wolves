#pragma once

class Scene;
class GameObject;

// ゲーム中の画面表示を作る(各PCで作る。Network::Spawn はしない)
GameObject* CreateMatchHud(Scene& scene);

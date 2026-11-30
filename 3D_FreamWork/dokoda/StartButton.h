#pragma once

class Scene;
class GameObject;

// タイトル画面のSTARTボタンを作る(押すとLobbySceneへ)
GameObject* CreateStartButton(Scene& scene);

#pragma once

class Scene;
class GameObject;
struct NetworkSpawnInfo;

// ミッション地点を作る(Network::Spawn のプレハブ。どのミッションかはプレハブ番号で分かる。
// 位置はホストが Spawn で決め、半径などは各PCの Missions.csv から読む)
GameObject* CreateMissionPoint(Scene& scene, const NetworkSpawnInfo& info);

// ミッション地点のプレハブを登録する(ホストもクライアントも、ゲームシーンの始めに呼ぶ)
void RegisterMissionPointPrefabs();

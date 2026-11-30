#pragma once
#include "../Engine/Core/Component.h"
#include "../Engine/Network/NetworkConfig.h"
#include <string>

class MissionManager;

enum class MissionType { Emote, Click, Item };

// ミッションの状態(この値だけをホストが全員に知らせる。経過秒や回数は知らせない)
enum class MissionProgress { NotStarted, InProgress, Cleared };

// ミッション地点1つ分。判定はホスト(と1人で遊ぶ時)だけがして、他の人は状態を受け取る
class MissionComponent : public Component
{
private:
	int missionID = 0;
	MissionManager* missionManager = nullptr;   // クリアを知らせる相手(クライアントは nullptr)

	MissionType type = MissionType::Click;
	std::wstring name;         // ミッションの名前(画面の案内に出す)
	std::wstring emoteTag;     // エモートのタグ
	int keyID = 0;             // クリックのキー
	unsigned int itemID = 0;   // 必要アイテム
	float duration = 0.0f;
	int count = 1;
	float radius = 1.0f;       // ミッションポイントの反応半径(座標はCSVからownerのtransformへ反映)
	bool loaded = false;       // CSVから読めたか(読めない時は何もしない)

	// 進捗(ホストだけが使う)
	float elapsed[Network::maxPlayers] = {};   // プレイヤーごとの、キーを押し続けている秒数
	bool counted[Network::maxPlayers] = {};    // 今の連続入力を回数に数え済みか
	int done = 0;
	bool cleared = false;
	MissionProgress progress = MissionProgress::NotStarted;

	void CheckClear();
	bool UpdateEmote(float dt);   // 戻り値は、今取り組んでいる人がいるか
	bool UpdateClick(float dt);
	bool UpdateItem(float dt);
	void ShareProgress(MissionProgress newProgress);
	void UpdateColor();

public:
	MissionComponent(int id, MissionManager* manager = nullptr) : missionManager(manager) {
		SetMissionID(id);
	}

	void SetMissionID(int id) { missionID = id; }   // AddComponentの直後(Initより前)に呼ぶ
	void Init() override;
	void Update(float dt) override;

	bool IsCleard() const { return cleared; }
	int GetMissionID() const { return missionID; }
	bool IsClickMission() const { return loaded && type == MissionType::Click; }   // キー操作のミッションか
	int GetKeyID() const { return keyID; }
	float GetRadius() const { return radius; }
	const std::wstring& GetName() const { return name; }
	MissionProgress GetProgress() const { return progress; }
};

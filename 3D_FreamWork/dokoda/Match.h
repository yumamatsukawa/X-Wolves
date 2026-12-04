#pragma once
#include <string>

// 対戦の決まり(定数・番号)と、シーンをまたいで残す設定
namespace Match
{
	static constexpr int MIN_PLAYERS = 2;      // 開始に必要な人数(テスト用に2人。4人にする時はここだけ直す。最大は Network::maxPlayers)

	static constexpr int LOBBY_SCENE_ID = 1;   // Network に教えるシーンの番号
	static constexpr int GAME_SCENE_ID = 2;

	static constexpr int RUNNER_PREFAB_ID = 1;    // Network::Spawn で使うプレハブの番号 (逃走者)
	static constexpr int ONI_PREFAB_ID = 2;       //                 同じく              (鬼)
	static constexpr int MISSION_PREFAB_ID = 100; //                 同じく              (ミッション地点。この番号+ミッションId で 100〜109 を使う)
	static constexpr int NPC_PREFAB_ID = 200;     //                 同じく              (NPC。この番号+NpcType で 200〜204 を使う)

	static constexpr const char* ONI_INDEX_KEY   = "OniIndex";   // 共有の値: 鬼にするプレイヤー番号
	static constexpr const char* RUNNER_FOUND_EVENT = "RunnerFound"; // EventBus: 鬼が逃走者を見つけた(逃走者のGameObjectを渡す)

	// 共有の値の名前: その鬼が操作できない残り秒数(0なら操作できる)
	inline std::string GetOniStunnedKey(int playerIndex) { return "OniStunned" + std::to_string(playerIndex); }
	// 共有の値の名前: その鬼が目くらまし中か(1=中)
	inline std::string GetOniBlindKey(int playerIndex) { return "OniBlind" + std::to_string(playerIndex); }

	// 共有の値の名前: その鬼の向き(度)
	inline std::string GetOniYawKey(int playerIndex) { return "OniYaw" + std::to_string(playerIndex); }
	inline std::string GetOniPitchKey(int playerIndex) { return "OniPitch" + std::to_string(playerIndex); }

	static constexpr const char* REMAINING_TIME_KEY = "RemainingTime"; // 共有の値: 残り時間(秒)
	static constexpr const char* MISSION_DONE_KEY   = "MissionDone";   // 共有の値: ミッション達成数
	static constexpr const char* MISSION_TOTAL_KEY  = "MissionTotal";  // 共有の値: ミッション総数
	static constexpr const char* GAME_RESULT_KEY    = "GameResult";    // 共有の値: 勝敗(GameManager::GameResult)

	static constexpr int LIGHT_SCENE_ID = 1;   // シーンに置くライトの同期の番号(1〜999)

	// 共有の値の名前: そのミッションの状態(MissionProgress)
	inline std::string GetMissionStateKey(int missionId) { return "Mission" + std::to_string(missionId); }
	// 共有の値の名前: そのNPCがフリーズ中か(1=中)
	inline std::string GetNpcFrozenKey(int networkId) { return "NpcFrozen" + std::to_string(networkId); }

	extern bool offline;      // 1人で遊ぶか(falseはLAN通信)
	extern bool offlineAsOni; // 1人で遊ぶ時に鬼で遊ぶか(falseは逃走者)

	// ルールを動かす側か(1人で遊ぶ時と、通信のホスト)
	bool IsAuthority();

	// Network::ChangeSceneForAll などで使うシーンの切り替え方を登録する
	void RegisterScenes();
}

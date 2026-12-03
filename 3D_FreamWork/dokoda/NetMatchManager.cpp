#include "NetMatchManager.h"
#include "Match.h"
#include "Player.h"
#include "Oni.h"
<<<<<<< Updated upstream
=======
#include "MissionPoint.h"
#include "NPC.h"
>>>>>>> Stashed changes
#include "LobbyScene.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/SceneManager.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Core/EventBus.h"
#include "../Engine/Network/Network.h"

void NetMatchManager::Init()
{
	online = !Match::offline;

	// プレハブの登録: ホストもクライアントも同じ内容で(クライアントはホストの知らせを受けてこれで作る)
	Network::RegisterPrefab(Match::RUNNER_PREFAB_ID, CreatePlayer);
	Network::RegisterPrefab(Match::ONI_PREFAB_ID, CreateOni);
<<<<<<< Updated upstream
=======
	RegisterMissionPointPrefabs(); // ミッション地点は MissionManager がホストで出現させる
	RegisterNpcPrefabs();          // NPCのプレハブを登録する(ホストもクライアントも呼ぶ)
>>>>>>> Stashed changes

	// 通信が切れたらロビーへ戻る(this を使うので、シーンの Uninit で EventBus を Clear する)
	EventBus::Get().Subscribe("NetworkDisconnected", [this]() { disconnected = true; });

	if (!online) SpawnOffline();
	else if (Network::GetState() == NetworkState::Hosting) SpawnStartMembers();
}

void NetMatchManager::SpawnOffline()
{
	if (Match::offlineAsOni)
	{
		SpawnRunner(-1, -1);   // 鬼で遊ぶ時は、体だけ置く
		SpawnOni(Network::GetLocalPlayerIndex());
	}
	else
	{
		SpawnRunner(Network::GetLocalPlayerIndex(), -1);
	}
}

void NetMatchManager::SpawnStartMembers()
{
	// ロビーで選んだ人が鬼。抜けていた時はホスト
	int oniIndex = Network::GetSharedValue(Match::ONI_INDEX_KEY, 0);
	if (!Network::IsPlayerConnected(oniIndex)) oniIndex = 0;

	for (int i = 0; i < Network::maxPlayers; i++)
	{
		if (!Network::IsPlayerConnected(i)) continue;
		if (i == oniIndex) SpawnOni(i);
		else SpawnRunner(i, i);
	}
}

void NetMatchManager::SpawnMissingRunners()
{
	// 抜けた人の物は Network が自動で消すので、ここでは足りない人の分を出すだけ
	for (int i = 0; i < Network::maxPlayers; i++)
	{
		if (Network::IsPlayerConnected(i) && !HasCharacter(i)) SpawnRunner(i, i);
	}
}

bool NetMatchManager::HasCharacter(int playerIndex) const
{
	for (const auto& item : NetworkObjects::GetAll())
	{
		if (item.second->GetOwnerPlayerIndex() == playerIndex) return true;
	}
	return false;
}

// positionIndexが負の時は中央に出す
void NetMatchManager::SpawnRunner(int ownerPlayerIndex, int positionIndex)
{
	// ================== とりあえずのスポーン位置 ====================

	constexpr float RUNNER_START_X = -6.0f; // 番号0の逃走者の出現位置X
	constexpr float RUNNER_SPACING = 4.0f;  // 逃走者どうしの間隔
	constexpr float RUNNER_HEIGHT = 1.0f;   // 逃走者の出現する高さ
	const float x = (positionIndex < 0) ? 0.0f : RUNNER_START_X + RUNNER_SPACING * positionIndex;
	Network::Spawn(*GetOwner()->GetScene(), Match::RUNNER_PREFAB_ID, ownerPlayerIndex, { x, RUNNER_HEIGHT, 0.0f });
}

void NetMatchManager::SpawnOni(int ownerPlayerIndex)
{
	// ================== とりあえずのスポーン位置 ====================

	constexpr XMFLOAT3 ONI_START_POSITION{ 0.0f, 15.0f, -15.0f };
	Network::Spawn(*GetOwner()->GetScene(), Match::ONI_PREFAB_ID, ownerPlayerIndex, ONI_START_POSITION);
}

void NetMatchManager::Update(float dt)
{
	// シーン切り替え中は何もしない
	if (Time::IsPaused()) return;

	// Esc: 抜けてロビーへ(ホストが抜けると、全員が切断される)
	if (Input::GetKeyDown(KEY_ESCAPE))
	{
		if (online) Network::Disconnect();
		SceneManager::Get().ChangeScene<LobbyScene>();
		return;
	}

	if (!online) return;

	// 切断された(シーン切り替え中に切れて、知らせを受け取れなかった時も含む)
	if (disconnected || Network::GetState() == NetworkState::Offline)
	{
		SceneManager::Get().ChangeScene<LobbyScene>();
		return;
	}

	if (Network::GetState() == NetworkState::Hosting) SpawnMissingRunners();
}

#include "MissionComponent.h"
#include "MissionManager.h"
#include "Match.h"
#include "MatchInput.h"
#include "../Engine/Data/Csv.h"
#include "../Engine/Physics/Physics.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Network/Network.h"
#include "../Engine/Render3D/MeshRenderer.h"
#include <windows.h>

void MissionComponent::Init()
{
	Csv table = Csv::Load(L"Assets/Data/Missions.csv");
	int row = table.FindRow("Id", std::to_wstring(missionID));
	if (row < 0 || missionID < 0 || missionID >= MatchInput::MISSION_INPUT_COUNT) {
		OutputDebugStringA("★ Mission: CSVに該当するIdが無いか、Idが0から9の外です\n");
		return;   // 条件が不明なので何も反応しない
	}

	name = table.GetString(row, "Name");
	type = static_cast<MissionType>(table.GetInt(row, "Type", 1));
	emoteTag = table.GetString(row, "EmoteTag");
	keyID = table.GetInt(row, "KeyID", 0);
	itemID = static_cast<unsigned int>(table.GetInt(row, "ItemID", 0));
	duration = table.GetFloat(row, "Duration", 0.0f);
	count = table.GetInt(row, "Count", 1);
	if (count < 1) count = 1;

	GetOwner()->transform.position = {
		table.GetFloat(row, "PosX", 0.0f),
		table.GetFloat(row, "PosY", 0.0f),
		table.GetFloat(row, "PosZ", 0.0f) };
	radius = table.GetFloat(row, "Radius", 1.0f);
	loaded = true;

	// 前の対戦の状態が残らないようにする
	if (Match::IsAuthority()) ShareProgress(MissionProgress::NotStarted);
}

void MissionComponent::Update(float dt)
{
	if (!loaded) return;

	// クライアントは、ホストが決めた状態を受け取るだけ
	if (!Match::IsAuthority())
	{
		progress = static_cast<MissionProgress>(Network::GetSharedValue(Match::GetMissionStateKey(missionID), 0));
		cleared = (progress == MissionProgress::Cleared);
		UpdateColor();
		return;
	}

	if (!Time::IsPaused() && !cleared)
	{
		bool working = false;
		switch (type) {
		case MissionType::Emote: working = UpdateEmote(dt); break;
		case MissionType::Click: working = UpdateClick(dt); break;
		case MissionType::Item:  working = UpdateItem(dt);  break;
		}

		CheckClear();

		// 状態: クリア済み → 進行中(誰かが操作中か、回数が残っている) → 未着手
		if (cleared) ShareProgress(MissionProgress::Cleared);
		else if (working || done > 0) ShareProgress(MissionProgress::InProgress);
		else ShareProgress(MissionProgress::NotStarted);
	}

	UpdateColor();
}

void MissionComponent::CheckClear()
{
	if (cleared || done < count) return;

	cleared = true;
	if (missionManager) missionManager->CompleteMission(missionID);
}

bool MissionComponent::UpdateEmote(float dt)
{
	// 未実装(エモートの仕組みがまだ無い)
	// プレイヤーが emoteTag のエモート中なら elapsed += dt
	// エモート終了イベントを受けたら done++
	return false;
}

bool MissionComponent::UpdateClick(float dt)
{
	// 範囲内の逃走者のうち、このミッションのキーを押している人を調べる(逃走者はトリガーなので Include)
	bool holding[Network::maxPlayers] = {};
	const int button = MatchInput::RUNNER_MISSION_FIRST + missionID;
	for (GameObject* runner : Physics::OverlapSphere(GetOwner()->transform.position, radius, "Player", QueryTriggers::Include))
	{
		auto* identity = runner->GetComponent<NetworkIdentityComponent>();
		if (!identity) continue;
		const int owner = identity->GetOwnerPlayerIndex();
		if (owner < 0 || owner >= Network::maxPlayers) continue;   // 操作する人がいない体

		const NetworkInput& input = Network::GetInput(owner);
		if (input.IsButtonDown(button) || input.WasButtonPressed(button)) holding[owner] = true;
	}

	bool working = false;
	for (int i = 0; i < Network::maxPlayers; i++)
	{
		if (holding[i]) {
			working = true;
			elapsed[i] += dt;
			// 押しっぱなしで連続加算されないよう、離すまで1回までにする
			if (!counted[i] && elapsed[i] >= duration) { done++; counted[i] = true; }
		}
		else {
			elapsed[i] = 0.0f;
			counted[i] = false;
		}
	}
	return working;
}

bool MissionComponent::UpdateItem(float dt)
{
	// 未実装(アイテムの仕組みがまだ無い)
	// 所持アイテムが itemID と一致していて、クリックされたら done++
	return false;
}

void MissionComponent::ShareProgress(MissionProgress newProgress)
{
	progress = newProgress;
	// 値が変わった時だけ送られる
	Network::SetSharedValue(Match::GetMissionStateKey(missionID), static_cast<int>(newProgress));
}

void MissionComponent::UpdateColor()
{
	auto* renderer = GetOwner()->GetComponent<MeshRenderer>(); if (!renderer) return;

	// 未着手=青、進行中=オレンジ、クリア=緑
	switch (progress) {
	case MissionProgress::NotStarted: renderer->SetColor(0.1f, 0.3f, 0.9f, 1.0f); break;
	case MissionProgress::InProgress: renderer->SetColor(1.0f, 0.5f, 0.0f, 1.0f); break;
	case MissionProgress::Cleared:    renderer->SetColor(0.1f, 0.9f, 0.2f, 1.0f); break;
	}
}

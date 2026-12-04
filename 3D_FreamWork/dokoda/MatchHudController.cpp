#include "MatchHudController.h"
#include "Match.h"
#include "GameManager.h"
#include "MissionComponent.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Network/Network.h"
#include "../Engine/Physics/Physics.h"
#include "../Engine/UI/Text.h"
#include <algorithm>
#include <string>

namespace
{
	constexpr float LEFT_X = -600.0f;        // 左上の文字の左端のX
	constexpr float TIME_Y = 320.0f;         // 残り時間のY
	constexpr float MISSION_Y = 285.0f;      // ミッション達成数のY
	constexpr float RESULT_Y = 120.0f;       // ゲーム終了の文字のY
	constexpr float STUN_Y = -180.0f;        // 鬼の停止秒数のY
	constexpr float GUIDE_Y = -220.0f;       // 1つ目の案内のY
	constexpr float LINE_GAP = 34.0f;        // 案内の行の間隔

	TextStyle MakeStyle(float size, TextAlign align, XMFLOAT4 color)
	{
		TextStyle style;
		style.size = size;
		style.align = align;
		style.color = color;
		style.fontName = L"Meiryo";
		style.outlineColor = { 0.f, 0.f, 0.f, 1.f };
		return style;
	}

	// キーの番号を、画面に出す名前にする
	std::wstring GetKeyName(int key)
	{
		if ((key >= KEY_A && key <= KEY_Z) || (key >= KEY_0 && key <= KEY_9)) return std::wstring(1, static_cast<wchar_t>(key)) + L"キー";
		if (key == KEY_SPACE) return L"スペースキー";
		if (key == KEY_ENTER) return L"Enterキー";
		if (key == KEY_SHIFT) return L"Shiftキー";
		if (key == KEY_CTRL) return L"Ctrlキー";
		if (key == MOUSE_LEFT) return L"左クリック";
		if (key == MOUSE_RIGHT) return L"右クリック";
		return L"キー番号" + std::to_wstring(key);
	}
}

void MatchHudController::Draw()
{
	const XMFLOAT4 white = { 1.f, 1.f, 1.f, 1.f };
	const XMFLOAT4 yellow = { 1.f, 0.9f, 0.4f, 1.f };
	const XMFLOAT4 red = { 1.f, 0.5f, 0.5f, 1.f };

	// 残り時間(まだ届いていない時は出さない)
	const int seconds = Network::GetSharedValue(Match::REMAINING_TIME_KEY, -1);
	if (seconds >= 0)
	{
		const std::wstring rest = (seconds % 60 < 10 ? L"0" : L"") + std::to_wstring(seconds % 60);
		Text::Draw(L"残り時間 " + std::to_wstring(seconds / 60) + L":" + rest, LEFT_X, TIME_Y, MakeStyle(28.f, TextAlign::Left, white));
	}

	// ミッション達成数
	const int total = Network::GetSharedValue(Match::MISSION_TOTAL_KEY, 0);
	if (total > 0)
	{
		Text::Draw(L"ミッション " + std::to_wstring(Network::GetSharedValue(Match::MISSION_DONE_KEY, 0)) + L" / " + std::to_wstring(total),
			LEFT_X, MISSION_Y, MakeStyle(24.f, TextAlign::Left, yellow));
	}

	// 勝敗が決まった時(結果画面はまだ無いので、1行だけ)
	const auto result = static_cast<GameManager::GameResult>(Network::GetSharedValue(Match::GAME_RESULT_KEY, 0));
	if (result != GameManager::GameResult::None)
	{
		const wchar_t* text = (result == GameManager::GameResult::OniWin) ? L"ゲーム終了: 鬼の勝ち"
			: (result == GameManager::GameResult::RunnerWin) ? L"ゲーム終了: 逃走者の勝ち" : L"ゲーム終了: 引き分け";
		Text::Draw(text, 0.f, RESULT_Y, MakeStyle(40.f, TextAlign::Center, white));
	}

	// 鬼本人の画面だけ: 動けない残り秒数
	const int stunSeconds = Network::GetSharedValue(Match::GetOniStunnedKey(Network::GetLocalPlayerIndex()), 0);
	if (stunSeconds > 0 && FindMyCharacter("Oni"))
	{
		Text::Draw(L"動けない あと" + std::to_wstring(stunSeconds) + L"秒", 0.f, STUN_Y, MakeStyle(32.f, TextAlign::Center, red));
	}

	// 逃走者本人の画面だけ: ミッションの案内
	if (GameObject* runner = FindMyCharacter("Player")) DrawMissionGuide(runner);
}

GameObject* MatchHudController::FindMyCharacter(const char* tag) const
{
	for (GameObject* object : GetOwner()->GetScene()->FindObjectsWithTag(tag))
	{
		auto* identity = object->GetComponent<NetworkIdentityComponent>();
		if (identity && identity->IsOwner()) return object;
	}
	return nullptr;
}

void MatchHudController::DrawMissionGuide(GameObject* runner) const
{
	float y = GUIDE_Y;
	for (GameObject* point : GetOwner()->GetScene()->FindObjectsWithTag("MissionPoint"))
	{
		auto* mission = point->GetComponent<MissionComponent>();
		if (!mission || !mission->IsClickMission() || mission->GetProgress() == MissionProgress::Cleared) continue;

		// 範囲内かは、ホストの判定と同じ調べ方
		const auto inRange = Physics::OverlapSphere(point->transform.position, mission->GetRadius(), "Player", QueryTriggers::Include);
		if (std::find(inRange.begin(), inRange.end(), runner) == inRange.end()) continue;

		std::wstring text = GetKeyName(mission->GetKeyID()) + L"で「" + mission->GetName() + L"」";
		if (mission->GetProgress() == MissionProgress::InProgress) text += L"(進行中)";
		Text::Draw(text, 0.f, y, MakeStyle(28.f, TextAlign::Center, { 1.f, 1.f, 1.f, 1.f }));
		y -= LINE_GAP;
	}
}

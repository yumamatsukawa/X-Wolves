#include "LobbyController.h"
#include "Match.h"
#include "GameScene.h"
#include "TitleScene.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Core/SceneManager.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Network/Network.h"
#include "../Engine/UI/Text.h"

void LobbyController::Init()
{
	localAddresses = Network::GetLocalAddresses();

	// 前の対戦の入力が残っていると次に参加した時にホストへ送られるので、空にする
	Network::SetLocalInput(NetworkInput());
}

void LobbyController::Update(float dt)
{
	// シーン切り替え中は操作を受け付けない
	if (Time::IsPaused()) return;

	// Esc: 抜けてタイトルへ
	if (Input::GetKeyDown(KEY_ESCAPE))
	{
		Network::Disconnect();
		SceneManager::Get().ChangeScene<TitleScene>(FadeTransition());
		return;
	}

	// X: 抜ける / 部屋を閉じる / 探すのをやめる
	if (Input::GetKeyDown(KEY_X))
	{
		autoJoin = false;
		Network::Disconnect();
	}

	if (Network::GetState() == NetworkState::Offline) UpdateOffline();
	else if (Network::GetState() == NetworkState::Hosting) UpdateHost();

	UpdateAutoJoin();
}

void LobbyController::UpdateOffline()
{
	if (Input::GetKeyDown(KEY_H))
	{
		// 部屋を作る(失敗の理由は画面のエラーに出る)
		autoJoin = false;
		Network::StopSearch();
		oniIndex = 0;
		Network::StartHost("Host");
	}
	else if (Input::GetKeyDown(KEY_J))
	{
		Join("127.0.0.1", Network::defaultPort);
	}
	else if (Input::GetKeyDown(KEY_F))
	{
		autoJoin = true;
		Network::StartSearch();
	}
	else if (Input::GetKeyDown(KEY_O))
	{
		Match::offlineAsOni = !Match::offlineAsOni;
	}
	else if (Input::GetKeyDown(KEY_P))
	{
		// 1人で遊ぶ
		autoJoin = false;
		Network::Disconnect();
		Match::offline = true;
		SceneManager::Get().ChangeScene<GameScene>(FadeTransition());
	}
}

void LobbyController::UpdateHost()
{
	// 鬼を選ぶ(選んでいた人が抜けた時はホストに戻す)
	if (!Network::IsPlayerConnected(oniIndex)) oniIndex = 0;
	if (Input::GetKeyDown(KEY_LEFT)) SelectOni(-1);
	if (Input::GetKeyDown(KEY_RIGHT)) SelectOni(1);

	// 選んでいる番号は、参加している人の画面にも出す
	Network::SetSharedValue(Match::ONI_INDEX_KEY, oniIndex);

	// 開始
	if (Input::GetKeyDown(KEY_ENTER) && Network::GetPlayerCount() >= Match::MIN_PLAYERS)
	{
		Network::ChangeSceneForAll(Match::GAME_SCENE_ID);
	}
}

void LobbyController::SelectOni(int direction)
{
	for (int step = 1; step <= Network::maxPlayers; step++)
	{
		const int next = (oniIndex + direction * step + Network::maxPlayers * step) % Network::maxPlayers;
		if (Network::IsPlayerConnected(next))
		{
			oniIndex = next;
			return;
		}
	}
}

void LobbyController::Join(const std::string& address, int port)
{
	autoJoin = false;
	Network::StopSearch();
	joinAddress = address;
	Network::Join(address, port, "Guest");
}

void LobbyController::UpdateAutoJoin()
{
	if (!autoJoin) return;

	// ほかの方法でつながったら、探すのをやめる
	if (Network::GetState() != NetworkState::Offline)
	{
		autoJoin = false;
		Network::StopSearch();
		return;
	}

	// 最初に見つかったホストへ参加する
	const std::vector<NetworkHostInfo>& found = Network::GetFoundHosts();
	if (found.empty()) return;
	const NetworkHostInfo host = found[0];   // Join の中で一覧が変わっても困らないようコピー
	Join(host.address, host.port);
}

void LobbyController::Draw()
{
	const NetworkState state = Network::GetState();
	const XMFLOAT4 white  = { 1.0f, 1.0f, 1.0f, 1.0f };
	const XMFLOAT4 cyan   = { 0.6f, 0.9f, 1.0f, 1.0f };
	const XMFLOAT4 yellow = { 1.0f, 0.9f, 0.4f, 1.0f };
	const XMFLOAT4 red    = { 1.0f, 0.5f, 0.5f, 1.0f };

	struct Line { std::wstring text; XMFLOAT4 color; };
	std::vector<Line> lines;
	lines.push_back({ L"ロビー", yellow });

	if (state == NetworkState::Hosting || state == NetworkState::Connected)
	{
		// 状態・自分の番号・人数
		const int myIndex = Network::GetLocalPlayerIndex();
		lines.push_back({ std::wstring(L"状態: ") + (state == NetworkState::Hosting ? L"ホスト中" : L"参加中")
			+ L"    自分: プレイヤー" + std::to_wstring(myIndex)
			+ L"    人数: " + std::to_wstring(Network::GetPlayerCount()) + L"/" + std::to_wstring(Network::maxPlayers), yellow });

		// 名簿(鬼に選ばれている番号に印を付ける)
		const int selected = Network::GetSharedValue(Match::ONI_INDEX_KEY, 0);
		for (int i = 0; i < Network::maxPlayers; i++)
		{
			std::wstring text = L"プレイヤー" + std::to_wstring(i) + L": ";
			if (Network::IsPlayerConnected(i))
			{
				text += ToWide(Network::GetPlayerName(i));
				if (i == myIndex) text += L"(自分)";
				if (i == selected) text += L"    ← 鬼";
			}
			else
			{
				text += L"-";
			}
			lines.push_back({ text, (Network::IsPlayerConnected(i) && i == selected) ? red : white });
		}
	}
	else
	{
		lines.push_back({ state == NetworkState::Connecting ? L"状態: 接続中..." : L"状態: オフライン", yellow });
	}

	// IPアドレス: ホストは自分のIP(参加する人に教える)、参加する側は参加先
	if (state == NetworkState::Hosting)
	{
		std::wstring text = L"ホストのIP:";
		for (size_t i = 0; i < localAddresses.size() && i < MAX_SHOWN_ADDRESSES; i++) text += L"  " + ToWide(localAddresses[i]);
		lines.push_back({ text + L"    ポート: " + std::to_wstring(Network::defaultPort), cyan });
	}
	else if (state != NetworkState::Offline)
	{
		lines.push_back({ L"ホストのIP: " + ToWide(joinAddress), cyan });
	}

	if (Network::IsSearching()) lines.push_back({ L"LANのホストを探しています(見つかると自動で参加します)", cyan });

	// エラー(接続できなかった・切断された、など)
	if (state == NetworkState::Offline && !Network::GetLastError().empty()) lines.push_back({ L"エラー: " + ToWide(Network::GetLastError()), red });

	// 操作説明
	lines.push_back({ L"", white });
	if (state == NetworkState::Offline)
	{
		lines.push_back({ L"H: ホストになる    F: LANのホストを探して参加    J: 127.0.0.1に参加(1台で試す用)", white });
		lines.push_back({ std::wstring(L"P: 1人で遊ぶ    O: 1人で遊ぶ時の役を切り替え(今: ") + (Match::offlineAsOni ? L"鬼" : L"逃走者") + L")", white });
		lines.push_back({ L"X: 探すのをやめる    Esc: タイトルへ", white });
	}
	else if (state == NetworkState::Hosting)
	{
		if (Network::GetPlayerCount() >= Match::MIN_PLAYERS) lines.push_back({ L"←→: 鬼を選ぶ    Enter: ゲーム開始", white });
		else lines.push_back({ L"←→: 鬼を選ぶ    開始には" + std::to_wstring(Match::MIN_PLAYERS) + L"人以上必要です", white });
		lines.push_back({ L"X: 部屋を閉じる    Esc: タイトルへ", white });
	}
	else
	{
		if (state == NetworkState::Connected) lines.push_back({ L"ホストがゲームを始めるのを待っています", white });
		lines.push_back({ L"X: 抜ける    Esc: タイトルへ", white });
	}

	TextStyle style;
	style.size = 24.0f;
	style.fontName = L"Meiryo";
	style.align = TextAlign::Left;

	float y = 300.0f; // 1行目の文字のY
	constexpr float LINE_GAP = 34.0f; // 行の間隔

	for (const Line& line : lines)
	{
		style.color = line.color;
		if (!line.text.empty()) Text::Draw(line.text, -560.0f, y, style);
		y -= LINE_GAP;
	}
}

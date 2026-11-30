#pragma once
#include "../Engine/Core/Component.h"
#include <string>
#include <vector>

// ロビーのキー操作(接続・鬼を選ぶ・開始)と、状態の表示
class LobbyController : public Component
{
private:
	std::vector<std::string> localAddresses; // このPCのIPアドレス
	std::string joinAddress;                 // 参加先のIPアドレス
	bool autoJoin = false;                   // ホストを探している間、最初に見つかったホストへ参加するか
	int oniIndex = 0;                        // ホストが鬼に選んでいるプレイヤー番号

	static constexpr size_t MAX_SHOWN_ADDRESSES = 3; // 画面に出すIPアドレスの数

	std::wstring ToWide(const std::string& text) {
		return std::wstring(text.begin(), text.end());
	}

	void UpdateOffline();                    // つないでいない時の操作
	void UpdateHost();                       // ホストの操作(鬼を選ぶ・開始)
	void UpdateAutoJoin();                   // 探している間、見つかったら参加する
	void SelectOni(int direction);           // 接続している次の番号に切り替える
	void Join(const std::string& address, int port);

public:
	void Init() override;
	void Update(float dt) override;
	void Draw() override;
};

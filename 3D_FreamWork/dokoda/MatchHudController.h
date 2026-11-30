#pragma once
#include "../Engine/Core/Component.h"

class GameObject;

// ゲーム中の画面表示(残り時間・ミッション達成数・案内・鬼の停止秒数)。各PCで自分の画面を作る
class MatchHudController : public Component
{
private:
	GameObject* FindMyCharacter(const char* tag) const;   // 自分が操作している物(無ければnullptr)
	void DrawMissionGuide(GameObject* runner) const;

public:
	void Draw() override;
};

#pragma once

#include "../Engine/Core/Component.h"

class EventManager : public Component
{
private:
	// イベントの種類
	enum class EventType
	{
		None,				// イベントなし
		NpcMoveChange,		// NPCの行動変化
		Jukebox,			// ジュークボックス操作
		Bomb,				// 爆弾解体
		Fireworks,			// 花火
		Blackout			// 停電
	};

	// 現在のイベント
	EventType currentEvent = EventType::None;

public:
	void Init() override;
	void Update(float dt) override;
	void Uninit() override;

	void Reset();

private:
	void SubscribeEvents();		// EventBusへ各イベントを登録
	void SetCurrentEvent(EventType eventType);	// 現在有効なEventを変更
};

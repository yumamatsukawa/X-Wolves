#include "EventManager.h"

#include "../Engine/Core/EventBus.h"

namespace
{
	// EventBusで使用するイベント名
	constexpr const char* EVENT_01_NAME = "EVENT-01";
	constexpr const char* EVENT_02_NAME = "EVENT-02";
	constexpr const char* EVENT_03_NAME = "EVENT-03";
	constexpr const char* EVENT_04_NAME = "EVENT-04";
	constexpr const char* EVENT_05_NAME = "EVENT-05";
}

void EventManager::Init()
{
	Reset();

	// EventBusへ登録
	SubscribeEvents();
}

void EventManager::Update(float dt)
{
	
}

void EventManager::Uninit()
{
	
}

void EventManager::Reset()
{
	// 初期状態
	currentEvent = EventType::None;	// イベントなし
}

void EventManager::SubscribeEvents()
{
	// EVENT-01
	EventBus::Get().Subscribe(EVENT_01_NAME, [this]()
		{
			SetCurrentEvent(EventType::NpcMoveChange);
		});

	// EVENT-02
	EventBus::Get().Subscribe(EVENT_02_NAME, [this]()
		{
			SetCurrentEvent(EventType::Jukebox);
		});

	// EVENT-03
	EventBus::Get().Subscribe(EVENT_03_NAME, [this]()
		{
			SetCurrentEvent(EventType::Bomb);
		});

	// EVENT-04
	EventBus::Get().Subscribe(EVENT_04_NAME, [this]()
		{
			SetCurrentEvent(EventType::Fireworks);
		});

	// EVENT-05
	EventBus::Get().Subscribe(EVENT_05_NAME, [this]()
		{
			SetCurrentEvent(EventType::Blackout);
		});
}

void EventManager::SetCurrentEvent(EventType eventType)
{
	// すでにEventが設定されている場合は変更しない
	if (currentEvent != EventType::None) return;

	// 現在有効なEventを設定
	currentEvent = eventType;
}
#include "GameManager.h"

#include "../Engine/Core/EventBus.h"
#include "../Engine/Core/MathUtil.h"
#include "../Engine/Core/Time.h"

namespace
{
	// MissionManagerからGameManagerへの通知名
	constexpr const char* MISSION_ENOUGH_COMPLETED = "MissionEnoughCompleted";	// 7個のMissinがクリア
	constexpr const char* MISSION_ALL_COMPLETED = "MissionAllCompleted";		// 全てのMissionクリア

	// GameManagerからEventManager・各イベント処理への通知名
	constexpr const char* EVENT_01_NAME = "EVENT-01";
	constexpr const char* EVENT_02_NAME = "EVENT-02";
	constexpr const char* EVENT_03_NAME = "EVENT-03";
	constexpr const char* EVENT_04_NAME = "EVENT-04";
	constexpr const char* EVENT_05_NAME = "EVENT-05";
}

void GameManager::Init()
{
	Reset();

	// MissionManagerからの達成通知を受け取る
	SubscribeMissionEvents();
}

void GameManager::Update(float dt)
{
	// ゲーム進行中ではない場合は処理を行わない
	if (gameState != GameState::Playing) return;
	
	// 即時終了条件を確認 (全mission達成、全員発見)
	CheckGameResult();

	// 勝敗が決まった場合はここでUpdateを終了する
	if (gameState != GameState::Playing) return;

	// 残り時間を減らす
	remainingTime -= dt;

	// 制限時間に到達
	if (remainingTime <= 0.0f)
	{
		remainingTime = 0.0f;

		// 時間切れ時の勝敗を確認
		CheckTimeUpResult();
		return;
	}

	// 残り2分のEvent発生条件を確認
	CheckEventTrigger();
}

void GameManager::Uninit()
{

}

void GameManager::StartGame()
{
	// 準備状態以外の場合は開始しない
	if (gameState != GameState::Ready) return;

	// ゲームの状態をPlayingに変える
	gameState = GameState::Playing;
}

void GameManager::Reset()
{
	// 初期状態
	gameState = GameState::Ready;	// 待機
	gameResult = GameResult::None;	// 勝敗なし
		
	remainingTime = TIME_LIMIT;		// 制限時間 (5分)
	
	runnerCount = INITIAL_RUNNER_COUNT;	// 逃走者数 (3人)
	oniCount = INITIAL_ONI_COUNT;		// 鬼数 (１人)

	enoughMissionsCompleted = false;	// 7個のMissionクリア (false)
	allMissionsCompleted = false;		// すべてのMissionクリア (false)

	eventDecided = false;	// イベントを行ったか (false)
}

void GameManager::FinishGame(GameResult result)
{
	if (gameState != GameState::Playing) return;

	if (result == GameResult::None) return;

	// 勝敗を確定
	gameResult = result;
	
	// ゲームの状態をResultに変える 
	gameState = GameState::Result;
}

bool GameManager::ChangeRunnerToOni()
{
	// ゲーム中以外は人数変更は行わない
	if (gameState != GameState::Playing) return false;

	// 逃走者が残っていない場合は変更しない
	if (runnerCount <= 0) return false;

	// 逃走者が1人減り、鬼が1人増える
	runnerCount--;
	oniCount++;

	return true;
}

void GameManager::SetPlayerCounts(int runners, int onis)
{
	runnerCount = runners;
	oniCount = onis;
}

// EventBusに登録
void GameManager::SubscribeMissionEvents()
{
	// 7個のMissionがクリアされた場合
	EventBus::Get().Subscribe(MISSION_ENOUGH_COMPLETED, [this]() 
		{ if (gameState != GameState::Playing) return;
			enoughMissionsCompleted = true; });

	// 全てのMissionがクリアされた場合 (7個もクリアされている)
	EventBus::Get().Subscribe(MISSION_ALL_COMPLETED, [this]()
		{	if (gameState != GameState::Playing) return;
			enoughMissionsCompleted = true;
			allMissionsCompleted = true;});
}

void GameManager::CheckGameResult()
{
	// 逃走者が0人 = 全員が見つかった
	if (runnerCount <= 0)
	{
		// 鬼の勝利でゲーム終了
		FinishGame(GameResult::OniWin);
		return;
	}

	// 共有Missionを10個すべて達成した
	if (allMissionsCompleted)
	{
		// 逃走者の勝利でゲーム終了
		FinishGame(GameResult::RunnerWin);
	}
}

void GameManager::CheckTimeUpResult()
{
	// 逃走者が0人 = 全員が見つかった
	// TimeUpギリギリで全員見つかった場合は鬼の勝利を優先する (変更可能)
	if (runnerCount <= 0)
	{
		// 鬼の勝利でゲーム終了
		FinishGame(GameResult::OniWin);
		return;
	}

	// Missionを7個以上達成している
	if (enoughMissionsCompleted)
	{
		FinishGame(GameResult::RunnerWin);
		return;
	}

	// それ以外は引き分け
	FinishGame(GameResult::Draw);
}
 
void GameManager::CheckEventTrigger()
{
	// このマッチですでにEventを判定している
	if (eventDecided) return;

	// ポーズ中はEventを判定しない
	if (Time::IsPaused()) return;

	// 残り2分より前は判定しない
	if (remainingTime > EVENT_TRIGGER_TIME) return;

	// Eventは1マッチにつき1回だけ判定する
	eventDecided = true;

	DecideAndPublishEvent();
}

// 発生させるイベントを決める
void GameManager::DecideAndPublishEvent()
{
	// Runner 3人 / Oni 1人
	if (runnerCount == 3 && oniCount == 1)
	{
		EventBus::Get().Publish(EVENT_01_NAME);
		return;
	}

	// Runner 2人 / Oni 2人
	if (runnerCount == 2 && oniCount == 2)
	{
		const int randomValue = Math::RandomRange(0, 1);

		if (randomValue == 0)
		{
			EventBus::Get().Publish(EVENT_02_NAME);
		}
		else
		{
			EventBus::Get().Publish(EVENT_03_NAME);
		}

		return;
	}

	// Runner 1人 / Oni 3人
	if (runnerCount == 1 && oniCount == 3)
	{
		const int randomValue = Math::RandomRange(0, 1);

		if (randomValue == 0)
		{
			EventBus::Get().Publish(EVENT_04_NAME);
		}
		else
		{
			EventBus::Get().Publish(EVENT_05_NAME);
		}

		return;
	}
}
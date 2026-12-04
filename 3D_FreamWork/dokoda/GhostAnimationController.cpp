#include "GhostAnimationController.h"
#include "../Engine/Animation/ModelAnimationComponent.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Time.h"
#include <cmath>

void GhostAnimationController::Init()
{
	animation = GetOwner()->GetComponent<ModelAnimationComponent>();
	if (!animation) return;

	// 最初は歩きの最初のポーズで止めておく
	animation->Play(clips.Idle);
	state = State::Idle;

	ResetSample();
}

void GhostAnimationController::Update(float dt)
{
	if (!animation) return;

	// ポーズ中は何もしない(明けたら測り直す)
	if (Time::IsPaused() || dt <= 0.0f)
	{
		needResync = true;
		return;
	}

	const DirectX::XMFLOAT3 position = GetOwner()->transform.position;
	const float moveX = position.x - lastPosition.x;
	const float moveY = position.y - lastPosition.y;
	const float moveZ = position.z - lastPosition.z;
	const bool teleported = moveX * moveX + moveY * moveY + moveZ * moveZ > TELEPORT_DISTANCE * TELEPORT_DISTANCE;
	lastPosition = position;

	// 出現直後・ワープ・ポーズ明けは測り直す
	if (waitTimer > 0.0f || teleported || needResync)
	{
		waitTimer -= dt;
		ResetSample();
		return;
	}

	// 一定の間隔で測る(同期や物理のがたつきをならす)
	sampleTimer += dt;
	horizontalTimer += dt;
	if (sampleTimer < SAMPLE_TIME) return;

	const float x = position.x - horizontalPosition.x;
	const float z = position.z - horizontalPosition.z;
	const float rawSpeed = std::sqrt(x * x + z * z) / horizontalTimer;
	const float verticalSpeed = std::fabs(position.y - samplePosition.y) / sampleTimer;

	// 空中の判定(ジャンプの頂点で切り替わらないように、少し待ってから着地にする)
	if (verticalSpeed > AIR_SPEED) airTimer = LAND_DELAY;
	else if (airTimer > 0.0f) airTimer -= sampleTimer;

	samplePosition = position;
	sampleTimer = 0.0f;
	ApplyState(rawSpeed);

	// 1回目の停止は水平の区間を持ち越す(追いついた分と平均して、一瞬走りになるのを防ぐ)
	if (stopCount != 1)
	{
		horizontalPosition = position;
		horizontalTimer = 0.0f;
	}
}

void GhostAnimationController::ResetSample()
{
	samplePosition = GetOwner()->transform.position;
	horizontalPosition = samplePosition;
	lastPosition = samplePosition;
	sampleTimer = 0.0f;
	horizontalTimer = 0.0f;
	stopCount = 0;
	needResync = false;
}

void GhostAnimationController::ApplyState(float rawSpeed)
{
	if (airTimer > 0.0f)
	{
		ChangeState(State::Jump);
		animation->SetSpeed(1.0f);
		return;
	}

	if (rawSpeed < STOP_SPEED)
	{
		ChangeState(State::Idle);
		animation->SetSpeed(1.0f);
		return;
	}

	ChangeState(rawSpeed < RUN_SPEED ? State::Walk : State::Run);
	animation->SetSpeed(state == State::Run ? 1.8f : 1.0f);
}

void GhostAnimationController::ChangeState(State nextState)
{
	// 変わった時だけ呼ぶ(終わったジャンプが最初から再生されないように)
	if (state == nextState) return;
	state = nextState;

	// CrossFadeは必ずループするので、ジャンプだけはPlayで1回再生する
	if (state == State::Jump) animation->Play(clips.jump, false);
	else if (state == State::Walk) animation->CrossFade(clips.walk, FADE_TIME);
	else if (state == State::Run) animation->CrossFade(clips.run, FADE_TIME);
	else animation->CrossFade(clips.Idle, FADE_TIME);
}

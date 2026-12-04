#pragma once

#include "../Engine/Core/Component.h"
#include <DirectXMath.h>
#include <string>

class ModelAnimationComponent;

// 切り替えに使うクリップ名(FBXに入っている名前)
struct GhostAnimationClips
{
	std::string walk;
	std::string run;
	std::string jump;
	std::string Idle;
};

// 移動に合わせてアニメーションを切り替える(位置の変化から速さを求めるので、全PCで動く)
class GhostAnimationController : public Component
{
private:
	static constexpr float SAMPLE_TIME = 0.1f;			// 速さを測る間隔(秒)
	static constexpr float SMOOTHING = 0.5f;			// 新しい速さを混ぜる割合
	static constexpr float STOP_SPEED = 1.0f;			// これ未満は停止
	static constexpr float RUN_SPEED = 8.0f;			// これ以上は走り(歩き10・ダッシュ20)
	static constexpr float AIR_SPEED = 3.0f;			// 上下の速さがこれを超えたら空中
	static constexpr float LAND_DELAY = 0.2f;			// 上下の動きがこの時間止まったら着地
	static constexpr float FADE_TIME = 0.05f;			// 切り替えにかける秒数
	static constexpr float SPAWN_WAIT = 0.3f;			// 出現直後に測らない時間(秒)
	static constexpr float TELEPORT_DISTANCE = 4.0f;	// 1フレームでこれ以上動いたらワープ扱い

	enum class State { Walk, Run, Jump, Idle };

	GhostAnimationClips clips;							// このオブジェクトが使うクリップ名
	ModelAnimationComponent* animation = nullptr;		// 再生役(Initで探す)
	State state = State::Walk;							// 今のアニメーション

	DirectX::XMFLOAT3 samplePosition{};					// 上下の測り始めの位置
	DirectX::XMFLOAT3 horizontalPosition{};				// 水平の測り始めの位置
	DirectX::XMFLOAT3 lastPosition{};					// 前のフレームの位置
	float sampleTimer = 0.0f;							// 上下を測り始めてからの時間
	float horizontalTimer = 0.0f;						// 水平を測り始めてからの時間
	float waitTimer = SPAWN_WAIT;						// 出現直後の待ち時間
	float horizontalSpeed = 0.0f;						// ならした水平の速さ
	float airTimer = 0.0f;								// 0より大きい間は空中
	int stopCount = 0;									// 続けて停止と測れた回数
	bool needResync = false;							// ポーズ明けに測り直す

	// 今の位置から測り直す
	void ResetSample();
	// 速さに合わせてアニメーションを切り替える
	void ApplyState(float rawSpeed);
	void ChangeState(State nextState);

public:
	explicit GhostAnimationController(const GhostAnimationClips& clipNames) : clips(clipNames) {}

	// ModelAnimationComponent を先に付けておくこと
	void Init() override;
	void Update(float dt) override;
};

#include "PlayerInputController.h"
#include "PlayerCameraController.h"
#include "MatchInput.h"
#include "MissionComponent.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Network/Network.h"

void PlayerInputController::Update(float dt)
{
	// ポーズ中・シーン切り替え中は操作を受け付けない
	if (Time::IsPaused()) return;

	auto* camera = GetOwner()->GetComponent<PlayerCameraController>(); if (!camera) return;

	// 移動: moveXが左右、moveYが前後
	NetworkInput input;
	if (Input::GetKeyPress(KEY_W)) input.moveY += 1.0f;
	if (Input::GetKeyPress(KEY_S)) input.moveY -= 1.0f;
	if (Input::GetKeyPress(KEY_A)) input.moveX -= 1.0f;
	if (Input::GetKeyPress(KEY_D)) input.moveX += 1.0f;

	// カメラの左右の向き(移動の基準)
	input.lookX = MatchInput::EncodeYaw(camera->GetYaw());
	input.SetButton(MatchInput::BUTTON_ACTIVE, true);

	// ライトの操作: Shift+矢印(回してよいかはホストが調べる)
	const bool shift = Input::GetKeyPress(KEY_SHIFT);
	input.SetButton(MatchInput::RUNNER_DASH, shift);
	input.SetButton(MatchInput::RUNNER_LIGHT_LEFT, shift && Input::GetKeyPress(KEY_LEFT));
	input.SetButton(MatchInput::RUNNER_LIGHT_RIGHT, shift && Input::GetKeyPress(KEY_RIGHT));
	input.SetButton(MatchInput::RUNNER_LIGHT_UP, shift && Input::GetKeyPress(KEY_UP));
	input.SetButton(MatchInput::RUNNER_LIGHT_DOWN, shift && Input::GetKeyPress(KEY_DOWN));

	// ミッションのキー: ミッションごとに、そのキーを押しているかを送る(範囲内かはホストが調べる)
	for (GameObject* point : GetOwner()->GetScene()->FindObjectsWithTag("MissionPoint"))
	{
		auto* mission = point->GetComponent<MissionComponent>();
		if (!mission || !mission->IsClickMission()) continue;
		const int key = mission->GetKeyID();
		if (key <= 0 || key > 255) continue;
		input.SetButton(MatchInput::RUNNER_MISSION_FIRST + mission->GetMissionID(), Input::GetKeyPress(key));
	}

	Network::SetLocalInput(input);
}

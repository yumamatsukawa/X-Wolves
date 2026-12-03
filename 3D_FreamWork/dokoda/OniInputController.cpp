#include "OniInputController.h"
#include "OniCameraController.h"
#include "MatchInput.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Network/Network.h"

void OniInputController::Update(float dt)
{
	// ポーズ中・シーン切り替え中は操作を受け付けない
	if (Time::IsPaused()) return;

	auto* camera = GetOwner()->GetComponent<OniCameraController>(); if (!camera) return;

	// 移動: moveXが左右、moveYが前後、E/Qが上下
	NetworkInput input;
	if (Input::GetKeyPress(KEY_W)) input.moveY += 1.0f;
	if (Input::GetKeyPress(KEY_S)) input.moveY -= 1.0f;
	if (Input::GetKeyPress(KEY_D)) input.moveX += 1.0f;
	if (Input::GetKeyPress(KEY_A)) input.moveX -= 1.0f;
	input.SetButton(MatchInput::BUTTON_UP, Input::GetKeyPress(KEY_E));
	input.SetButton(MatchInput::BUTTON_DOWN, Input::GetKeyPress(KEY_Q));
	input.SetButton(MatchInput::BUTTON_CLICK, Input::GetKeyPress(MOUSE_LEFT));
	input.SetButton(MatchInput::BUTTON_ABILITY, Input::GetKeyPress(KEY_R));

	// 視線の向き
	input.lookX = MatchInput::EncodeYaw(camera->GetYaw());
	input.lookY = MatchInput::EncodePitch(camera->GetPitch());

	// ホイールは合計で送る
	wheelTotal += Input::GetMouseWheel();
	MatchInput::SetWheelTotal(input, wheelTotal);
	input.SetButton(MatchInput::BUTTON_ACTIVE, true);

	Network::SetLocalInput(input);
}

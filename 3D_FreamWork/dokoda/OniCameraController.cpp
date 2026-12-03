#include "OniCameraController.h"
#include "Match.h"
#include "../Engine/Network/Network.h"
#include "../Engine/Core/GameEngine.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Core/MathUtil.h"
#include "../Engine/Core/Time.h"
#include "../Engine/Render/Image.h"
#include <cmath>

void OniCameraController::Init() {
    Image::SetCamera3DAutoSync(false);

    // マウスで視点を動かすので、カーソルを固定する
    Input::SetCursorLocked(true);
}

void OniCameraController::Uninit() {
    Image::SetCamera3DAutoSync(true);
    Input::SetCursorLocked(false);
}

void OniCameraController::Update(float dt) {

    GameObject* oni = GetOwner(); if (!oni) return;

    // 視点操作: ポーズ中は受け付けない
    if (Time::IsPaused()) return;

    if (Input::IsCursorLocked())
    {
        // 操作不可中は、視点を動かさない(操作不可はホストが決めて、共有の値で届く)
        if (Network::GetSharedValue(Match::GetOniStunnedKey(Network::GetLocalPlayerIndex()), 0) == 0)
        {
            const XMFLOAT2 delta = Input::GetMouseDelta();
            yaw += delta.x * MOUSE_SENSITIVITY;
            pitch -= delta.y * MOUSE_SENSITIVITY;
            pitch = Math::Clamp(pitch, -PITCH_LIMIT, PITCH_LIMIT);
        }
    }
    else if (Input::GetKeyDown(MOUSE_LEFT))
    {
        // 固定が解除されていたら、左クリックで固定し直す
        Input::SetCursorLocked(true);
    }

    // 鬼の位置から、視線の向きを見る
    Camera& camera3D = Image::GetCamera3D();
    const XMFLOAT3 pos = oni->transform.position;
    camera3D.position = pos;
    camera3D.target = pos + GetLookDirection();
    camera3D.up = { 0.0f, 1.0f, 0.0f };
}

XMFLOAT3 OniCameraController::GetLookDirection() const {
    return MakeLookDirection(yaw, pitch);
}

XMFLOAT3 OniCameraController::MakeLookDirection(float yaw, float pitch) {
    const float cosPitch = std::cos(pitch);
    return {
        std::sin(yaw) * cosPitch,
        std::sin(pitch),
        std::cos(yaw) * cosPitch
    };
}

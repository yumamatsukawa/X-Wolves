#pragma once
#include "../Engine/Core/Component.h"
#include <DirectXMath.h>

class OniCameraController : public Component
{
private:
    static constexpr float MOUSE_SENSITIVITY = 0.003f;      // マウス感度
    static constexpr float PITCH_LIMIT = XM_PIDIV2 - 0.05f; // 上下の向きの限界

    float yaw = 0.0f;         // 左右の向き（ラジアン。0で+Z、増えると右）
    float pitch = -XM_PIDIV4; // 上下の向き（ラジアン。負で下向き。最初は斜め下45度）

public:
    void Init() override;
    void Update(float dt) override;
    void Uninit() override;

    // 視線の向き
    XMFLOAT3 GetLookDirection() const;
};

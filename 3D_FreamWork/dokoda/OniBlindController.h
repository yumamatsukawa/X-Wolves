#pragma once
#include "../Engine/Core/Component.h"
#include "../Engine/Core/Timer.h"
#include "../Engine/Render3D/Mesh.h"
#include "../Engine/Render3D/Material.h"

// 鬼の目くらまし: 時間を数えるのはホスト、白い板は全員の画面に描く
class OniBlindController : public Component
{
private:
	static constexpr float BLIND_DURATION = 3.0f; // 目くらましの秒数
	static constexpr float BOARD_WIDTH = 2.0f;    // 板の幅(画面を覆う大きさ)
	static constexpr float BOARD_HEIGHT = 1.2f;   // 板の高さ

	Timer blindTimer{ BLIND_DURATION };  // 目くらましの時間を数える
	Mesh mesh;                           // 板の形(薄い立方体)
	Material material;                   // 板の見た目
	bool meshReady = false;              // 形を作れたか

public:
	void Init() override;
	void Update(float dt) override;
	void Draw() override;
	void Uninit() override;

	void Blind();   // 光が当たった時に呼ぶ(ホストだけ)
};
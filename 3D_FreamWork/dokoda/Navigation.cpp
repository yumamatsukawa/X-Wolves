#include "Navigation.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Behavior/NavGridComponent.h"

GameObject* CreateNavigation(Scene& scene) {
	
	GameObject* navigation = scene.CreateObject("Navigation", "Navigation");

	NavGridSettings settings;

	// 150 * 150 のGridを作成
	settings.origin = { -75.0f, 0.0f, -75.0f };		// 作成位置
	settings.size = { 150.0f, 150.0f };				// 全体の大きさ	
	settings.cellSize = 1.0f;						// 1マスの大きさ
	settings.plane = MovePlane::XZ;					// 平面の向き
	settings.agentRadius = 0.5f;					// NPCの大きさ (1.0f) の半分
	settings.baseHeight = 0.0f;						// 地面の高さ (mapのyはpos0.0f, scl 1.0f)
	settings.agentHeight = 1.0f;					// NPCの高さ (1.0f)

	// 既定値30.0fではagentHeight(1.0f)を超えるため0.3fに設定
	settings.maxStepHeight = 0.3f;					// NPCが乗り越えられる段差の高さ

	navigation->AddComponent<NavGridComponent>(settings);

	return navigation;
}


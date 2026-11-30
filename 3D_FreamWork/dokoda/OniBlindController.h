#pragma once
#include"../Engine/Core/Component.h"

class LightController;

class OniBlindController :public Component
{
private:
	LightController* lightController = nullptr;

public:
	void Init() override;
	void Draw() override;
};
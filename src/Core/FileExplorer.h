#pragma once
#include "ImGuiApp.h"

class Application : public ImGuiApp<Application> {
public:
	Application() = default;
	~Application() = default;
	void Update();
	void StartUp();
};
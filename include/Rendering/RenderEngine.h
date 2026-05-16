#include "Components/CameraComponent.h"
#include "Components/CharacterRendererComponent.h"
#include "Components/RendererComponent.h"
#include "Input/InputManager.h"
#include "registry.h"
#pragma once

class GameObject;
class Scene;

class RenderEngine {
	public:
		bool paused = true;
		bool displayAxes = false;
		ObjectID selectedObjectID;
		Scene& scene;
		CameraComponent* camera = nullptr;
		CameraComponent pausedCamera;

	RenderEngine(Scene& scene);

	void start();

	CameraComponent createPauseCamera();

	void update(float dt);

	void render(float aspect);

	void drawAxes();



};

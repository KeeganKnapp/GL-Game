#include "Components/CameraComponent.h"
#include "Components/CharacterRendererComponent.h"
#include "Components/RendererComponent.h"
#include "registry.h"
#pragma once

class GameObject;
class Scene;

class RenderEngine {
	public:
		bool paused = true;
		ObjectID selectedObjectID;
		Scene& scene;
		CameraComponent* camera = nullptr;
		CameraComponent* pausedCamera = nullptr;

	RenderEngine(Scene& scene);

	void start();

	void update(float dt);

	void render(float aspect);

	void drawAxes();



};

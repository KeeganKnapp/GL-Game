#include "Components/CameraComponent.h"
#include "Components/CharacterRendererComponent.h"
#include "Components/RendererComponent.h"
#include "registry.h"
#pragma once

class GameObject;

class RenderEngine {
	public:
		Registry<Component, ComponentID>& componentRegistry;
		CameraComponent* camera = nullptr;

	RenderEngine(Registry<Component, ComponentID>& componentRegistry);

	void start();

	void update(float dt);

	void render(float aspect);





};

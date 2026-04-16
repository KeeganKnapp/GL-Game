#pragma once
#include "Engine/Component.h"
#include "Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <queue>
#include "Input/InputAction.h"

class ControlsComponent : public Component {
	public:
		TransformComponent* ownerTransform;
		PhysicsComponent* ownerPhysics;
		std::queue<InputAction> inputActions;

	void start() override {}

	void update(float dt) override;

	void setOwner(GameObject* obj) override;

	void addInputAction(InputAction action);

	UIDefinition getUI() override;

};

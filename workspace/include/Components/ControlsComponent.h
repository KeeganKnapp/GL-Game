#pragma once
#include "Engine/Component.h"
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <queue>

class TransformComponent;
class PhysicsComponent;
enum class InputAction;
class InputManager;

class ControlsComponent : public Component {
	public:
		TransformComponent* ownerTransform;
		PhysicsComponent* ownerPhysics;


	using Component::Component;


	json serialize() const override;

	std::string getTypeName() const override;



	void start() override {}

	void update(float dt, InputManager&);

	UIDefinition getUI() override;

};

#pragma once

#include "Components/ControlsComponent.h"
#include "Engine/Component.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Engine/Scene.h"

class EnemyComponent : public Component {
public:
	PhysicsComponent* ownerPhysics;


	EnemyComponent(GameObject* owner) : Component(owner) {}

	void update(float dt, std::vector<ControlsComponent*>);

	void start() override {};

	std::string getTypeName() const override {
		return "EnemyComponent";
	}

	json serialize() const override {
		return {
			{"type", getTypeName()}
		};
	}


	UIDefinition getUI() override;
};

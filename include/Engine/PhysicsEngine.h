#pragma once
#include <glm/glm.hpp>
#include "Components/TransformComponent.h"
class PhysicsComponent;
class GameObject;
class Scene;

struct Collision {
	bool hit = false;
	glm::vec2 normal{0.0f, 0.0f};
	float penetration = 0.0f;
	TransformComponent* other = nullptr;
};

class PhysicsEngine {
	public:
		Scene& scene;
		bool enabled = false;

	PhysicsEngine(Scene& scene);

	void update(float dt);

	void applyPhysics(PhysicsComponent* physics, float dt);

	Collision checkCollision(TransformComponent* one, glm::vec2 newPos, TransformComponent* two);

};



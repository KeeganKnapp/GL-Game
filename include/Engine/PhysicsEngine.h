#pragma once
#include <glm/glm.hpp>
#include "registry.h"

class GameObject;
class Scene;

struct Collision {
	bool hit = false;
	glm::vec2 normal{0.0f, 0.0f};
	float penetration = 0.0f;
	GameObject* other = nullptr;
};

class PhysicsEngine {
	public:
		Scene& scene;
		bool enabled = false;

	PhysicsEngine(Scene& scene);

	void update(float dt);

	void applyPhysics(GameObject* obj, float dt);

	Collision checkCollision(GameObject* one, glm::vec2 newPos, GameObject* two);
};



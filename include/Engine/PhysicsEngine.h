#pragma once
#include <glm/glm.hpp>
#include "registry.h"

class GameObject;


struct Collision {
	bool hit = false;
	glm::vec2 normal{0.0f, 0.0f};
	float penetration = 0.0f;
	GameObject* other = nullptr;
};

class PhysicsEngine {
	public:
		Registry<GameObject, ObjectID>& gameObjectRegistry;
		bool enabled = false;

	PhysicsEngine(Registry<GameObject, ObjectID>& gameObjectRegistry);

	void update(float dt);

	void applyPhysics(GameObject* obj, float dt);

	Collision checkCollision(GameObject* one, glm::vec2 newPos, GameObject* two);
};



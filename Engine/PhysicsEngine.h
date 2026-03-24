#include "GameObject.h"
#include <glm/glm.hpp>
#include <Engine/GameObject.h>
#include <Components/PhysicsComponent.h>
#include <vector>


class PhysicsEngine {
	public:
		vector<GameObject*> worldObjects;
		

	PhysicsEngine(vector<GameObject*> worldObjects) {
		this -> worldObjects = worldObjects;
	}

	void update(float dt) {
		applyPhysics(dt);
	}


	void applyPhysics(float dt) {
		for (GameObject* obj : worldObjects) {
			auto* transform = obj->getComponent<TransformComponent>();
			auto* physics = obj->getComponent<PhysicsComponent>();

			if (!transform || !physics) continue;

			if (physics->useGravity) {
				physics->acceleration.y = 980.0f;
			}

			physics->velocity += physics->acceleration * dt;
			transform->pos += physics->velocity * dt;
		}
	}


};

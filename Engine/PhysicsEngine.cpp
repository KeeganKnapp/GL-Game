#include "Engine/PhysicsEngine.h"
#include "Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"
#include "Engine/GameObject.h"


PhysicsEngine::PhysicsEngine(Scene& scene) : scene(scene) {}


void PhysicsEngine::update(float dt) {
	if(enabled) {
		for (ComponentID id : scene.getAllTComponents<PhysicsComponent>()) {
			PhysicsComponent* physics = dynamic_cast<PhysicsComponent*>(scene.tryGetComponent(id));

			if(physics)
				applyPhysics(physics , dt);
		}
	}

}



void PhysicsEngine::applyPhysics(PhysicsComponent* physics, float dt) {

	TransformComponent& transform = physics->owner->transform;

	physics->grounded = false; //reset grounded before collision checks

	physics->acceleration.y = physics->useGravity ? 980.0f : 0.0f;

	physics->velocity.x += physics->acceleration.x * dt;

	if (!physics->grounded)
		physics->velocity.y += physics->acceleration.y * dt;


	glm::vec2 np = transform.pos + physics->velocity * dt;
	//bool willCollide = false;



	//check collision with all other objects in registry (gameObjects)
	for (ObjectID id: scene.getAllTComponents<TransformComponent>()) {
		TransformComponent* transform2 = dynamic_cast<TransformComponent*>(scene.tryGetComponent(id));

		if(!transform2) continue;

		if(&transform == transform2) continue;


		Collision col = checkCollision(&transform, np, transform2);

		if(col.hit) {
			np += col.normal * col.penetration;

			// Floor
			if (col.normal.y < -0.5f) {
				if (physics->velocity.y > 0.0f)
					physics->velocity.y = 0.0f;

				physics->grounded = true;
			}
			//ceiling
			else if (col.normal.y > 0.5f) {
				if (physics->velocity.y < 0.0f)
					physics->velocity.y = 0.0f;
			}
			// wall
			else if (col.normal.x != 0.0f) {
				if ((col.normal.x < 0.0f && physics->velocity.x > 0.0f) ||
					(col.normal.x > 0.0f && physics->velocity.x < 0.0f)) {
					physics->velocity.x = 0.0f;
				}

				// if we're barely above the top while touching side, don't let gravity drag us through
				float myBottom = np.y + transform.scale.y / 2.0f;
				float otherTop = transform2->pos.y - transform2->scale.y / 2.0f;

				if (std::abs(myBottom - otherTop) < 10.0f && physics->velocity.y >= 0.0f) {
					np.y = otherTop - transform.scale.y / 2.0f;
					physics->velocity.y = 0.0f;
					physics->grounded = true;
				}
			}
		}

	}

	transform.pos = np;	




	//full bouncy physics?

}



Collision PhysicsEngine::checkCollision(TransformComponent* one, glm::vec2 newPos, TransformComponent* two) // AABB - AABB collision
{
	if(!two->owner->isSolid) {
		return Collision{.hit = false};
	}
	//for now we use the scale of the object as the collision box
	//no check for solidity or if other has physics component on it
	//
	Collision col = {
		.hit = false,
		.normal = glm::vec2{0.0f,0.0f},
		.penetration = 0.0f,
		.other = nullptr
	};



	float dx = newPos.x - two->pos.x;
	float overlapx = (one->scale.x/2.0f + two->scale.x/2.0f) - std::abs(dx);

	float dy = newPos.y - two->pos.y;
	float overlapy = (one->scale.y/2.0f + two->scale.y/2.0f) - std::abs(dy);

	if(overlapx <= 0 || overlapy <= 0) {
		col.hit = false;
		return col;
	}

	col.hit = true;
	col.other = two;

	glm::vec2 normal(0.0f, 0.0f);
	float penetration = 0.0f;

	if (overlapx < overlapy) {
		if (dx > 0) {
			normal = glm::vec2(1.0f, 0.0f);
		}
		else {
			normal = glm::vec2(-1.0f, 0.0f);
		}

		penetration = overlapx;
	} else {
		if (dy > 0)
			normal = glm::vec2(0.0f, 1.0f);   // A is below B, push A downward
		else
			normal = glm::vec2(0.0f, -1.0f);  // A is above B, push A upward
		//
		penetration = overlapy;
	}

	col.normal = normal;
	col.penetration = penetration;


	return col;
}







#pragma once
#include "GameObject.h"
#include <glm/glm.hpp>
#include <Engine/GameObject.h>
#include <Components/PhysicsComponent.h>
#include <Components/TransformComponent.h>
#include <Components/CameraComponent.h>
#include "registry.h"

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
		

	PhysicsEngine(Registry<GameObject, ObjectID>& gameObjectRegistry) : gameObjectRegistry(gameObjectRegistry) {}


	void update(float dt) {
		if(enabled) {
			GameObject* gobj = nullptr;	

			for (auto& [id1, objPtr] : gameObjectRegistry.getAll()) {
				gobj = objPtr.get();
				applyPhysics(gobj , dt);
			}
		}

	}



	void applyPhysics(GameObject* obj, float dt) {
			TransformComponent* transform = obj->transform;
			PhysicsComponent* physics = obj->getComponent<PhysicsComponent>();

			if(!transform || !physics) return;


			physics->grounded = false; //reset grounded before collision checks

			//gravity
			if (physics->useGravity && !physics->grounded) {
				physics->acceleration.y = 980.0f;
			}

			physics->velocity.x += physics->acceleration.x * dt;

			if (!physics->grounded)
				physics->velocity.y += physics->acceleration.y * dt;


			glm::vec2 np = transform->pos + physics->velocity * dt;
			//bool willCollide = false;



			//check collision with all other objects in registry (gameObjects)
			for (auto& [id2, objPtr2] : gameObjectRegistry.getAll()) {
				GameObject* obj2 = objPtr2.get();

				if(obj2 == obj) continue;
				

				Collision col = checkCollision(obj, np, obj2);
				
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
					//wall
					else if (col.normal.x != 0.0f) {
						if ((col.normal.x < 0.0f && physics->velocity.x > 0.0f) ||
							(col.normal.x > 0.0f && physics->velocity.x < 0.0f)) {
							physics->velocity.x = 0.0f;
						}
					}
				}

			}

			transform->pos = np;	


			

			//full bouncy physics?
			
		}



	Collision checkCollision(GameObject* one, glm::vec2 newPos, GameObject* two) // AABB - AABB collision
	{
		if(!two->isSolid) {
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
		
		TransformComponent* transform1 = one->getComponent<TransformComponent>();
		TransformComponent* transform2 = two->getComponent<TransformComponent>();

		if(!transform1 || !transform2) return col;
		

		float dx = transform2->pos.x - transform1->pos.x;
		float overlapx = (transform2->scale.x/2.0f + transform1->scale.x/2.0f) - std::abs(dx);

		float dy = transform2->pos.y - transform1->pos.y;
		float overlapy = (transform2->scale.y/2.0f + transform1->scale.y/2.0f) - std::abs(dy);

		if(overlapx <= 0 || overlapy <= 0) {
			col.hit = false;
			return col;
		}
		
		col.hit = true;
		col.other = two;

		glm::vec2 normal(0.0f, 0.0f);
		float penetration = 0.0f;

		if (overlapx < overlapy) {
			// xaxis collision
			if (dx > 0) {
				normal = glm::vec2(-1.0f, 0.0f); // B is to right of A
			}
			else {
				normal = glm::vec2(1.0f, 0.0f);  // B is left of A
			}
			penetration = overlapx;
		} else {
			// yaxis collision
			if (dy > 0)
				normal = glm::vec2(0.0f, -1.0f); // B below a
			else
				normal = glm::vec2(0.0f, 1.0f);

			penetration = overlapy;
		}

		col.normal = normal;
		col.penetration = penetration;


		return col;
	}






		/*
		if(rightA >= leftB && leftA <= rightB && bottomA >= topB && topA <= bottomB) {
			return true;
		}
	*/
};



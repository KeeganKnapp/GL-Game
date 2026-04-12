#pragma once
#include "GameObject.h"
#include <glm/glm.hpp>
#include <Engine/GameObject.h>
#include <Components/PhysicsComponent.h>
#include <unordered_map>
#include <vector>
#include "registry.h"

struct Collision {
	bool hit = false;
	glm::vec2 normal{0.0f, 0.0f};
	float penetration = 0.0f;
	GameObject* other = nullptr;
};

class PhysicsEngine {
	public:
		Registry<GameObject, ObjectID> gameObjects;
		bool enabled = false;
		

	void update(float dt) {
		if(enabled)	
			applyPhysics(dt);


	}


	ObjectID createGameObject(Registry<Component, ComponentID>& componentRegistry) {
		auto uptr = std::make_unique<GameObject>(componentRegistry);
		return gameObjects.add(std::move(uptr));
	}

	ObjectID addGameObject(GameObject* obj, Registry<Component, ComponentID>& componentRegistry) {
		std::unique_ptr<GameObject> uptr(obj);	
		return gameObjects.add(std::move(uptr));
	}

	GameObject* getGameObject(ObjectID id) {
		return gameObjects.tryGet(id);
	}

	auto& getAllGameObjects() {
		return gameObjects.getAll();
	}
	
	GameObject* getGameObjectAt(glm::vec2& pos) {
		for(auto& [id, objPtr] : gameObjects.getAll()) {
			GameObject* obj = objPtr.get();
			auto* transform = obj->getComponent<TransformComponent>();
			auto* camera = obj->getComponent<CameraComponent>();

			if(camera) continue;

			float px = obj->transform->pos.x;
			float py = obj->transform->pos.y;
			float sx = obj->transform->scale.x;
			float sy = obj->transform->scale.y;

			if(pos.x > px - sx/2 && pos.x < px + sx/2 &&
      				pos.y > py - sy/2 && pos.y < py + sy/2)
				return obj;
		}

		return nullptr;
	}

	void applyPhysics(float dt) {
		
		for (auto& [id, objPtr] : gameObjects.getAll()) {
			GameObject* obj = objPtr.get();
			
			auto* transform = obj->getComponent<TransformComponent>();
			auto* physics = obj->getComponent<PhysicsComponent>();


			for(ObjectID childID : obj->childrenIDs) {
				GameObject* child = getGameObject(childID);
				child->transform->pos = transform->pos;
			} //update child transforms to match parent, for now we assume they are all at 0,0 relative to parent, need to add local transform and update that with parent transform in the future.

			obj->update(dt); //update game object in here for now, is supposed to be for non physics related, need to add component registry and update physics components in here.

			if (!transform || !physics) continue;


			physics->grounded = false; //reset grounded before collision checks

			if (physics->useGravity && !physics->grounded) {
				physics->acceleration.y = 980.0f;
			}



			physics->velocity.x += physics->acceleration.x * dt;

			if (!physics->grounded)
				physics->velocity.y += physics->acceleration.y * dt;


			glm::vec2 np = transform->pos + physics->velocity * dt;
			//bool willCollide = false;



			//check collision with all other objects in registry (gameObjects)
			for (auto& [id2, objPtr2] : gameObjects.getAll()) {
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

		/*
		float leftA   = newPos.x - one->transform->scale.x / 2.0f;
		float rightA  = newPos.x + one->transform->scale.x / 2.0f;
		float topA    = newPos.y - one->transform->scale.y / 2.0f;
		float bottomA = newPos.y + one->transform->scale.y / 2.0f;

		float leftB   = two->transform->pos.x - two->transform->scale.x / 2.0f;
		float rightB  = two->transform->pos.x + two->transform->scale.x / 2.0f;
		float topB    = two->transform->pos.y - two->transform->scale.y / 2.0f;
		float bottomB = two->transform->pos.y + two->transform->scale.y / 2.0f;


		col.hit = 
		(rightA > leftB &&
		leftA  < rightB &&
		bottomA > topB &&
		topA    < bottomB)
		*/

		float dx = two->transform->pos.x - one->transform->pos.x;
		float overlapx = (two->transform->scale.x/2.0f + one->transform->scale.x/2.0f) - std::abs(dx);

		float dy = two->transform->pos.y - one->transform->pos.y;
		float overlapy = (two->transform->scale.y/2.0f + one->transform->scale.y/2.0f) - std::abs(dy);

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



#pragma once

#include <vector>
#include <memory>
#include <type_traits>
#include <string>

#include "Engine/Component.h"
#include "Components/TransformComponent.h"
#include "Rigging/Character.h"
#include "registry.h"

class Character;

class GameObject {
public:
	std::vector<std::unique_ptr<Component>> components;
	std::string name; 
	std::vector<ObjectID> childrenIDs;
	TransformComponent* transform = nullptr;

	template<typename T, typename... Args>
	T* addComponent(Args&&... args) {
		static_assert(std::is_base_of<Component, T>::value, "T must derive from Component");

		auto comp = std::make_unique<T>(std::forward<Args>(args)...);
		comp->owner = this;

		T* ptr = comp.get();
		components.emplace_back(std::move(comp));

		ptr->start();

		return ptr;
	}

	template<typename T>
	T* getComponent() {
		for (auto& comp : components) {
			if (auto casted = dynamic_cast<T*>(comp.get())) {
				return casted;
			}
		}
		return nullptr;
	}

	vector<Component*> getAllComponents() {
		vector<Component*> comps;
		for (auto& comp : components) {
			comps.push_back(comp.get());
		}
		return comps;
	}


	void addChild(ObjectID childID) {
		childrenIDs.push_back(childID);
	}


	void start() {
		for (auto& comp : components) {
			comp->start();
		}
	}


	void update(float dt) {
		for (auto& comp : components) {
			comp->update(dt);
		}
	}



	//OLD
	float x = 0.0f, y = 0.0f, z = 0.0f;

	float sizeX = 1.0f;
	float sizeY = 1.0f;

	float colorR = 1.0f;
	float colorG = 1.0f;
	float colorB = 1.0f;

	float mass = 1.0f;

	float vx = 0.0f, vy = 0.0f;
	float ax = 0.0f, ay = 0.0f;
	float fx = 0.0f, fy = 0.0f;

	float repeatX = 64.0f;
	float repeatY = 64.0f;

	bool isSolid = false;
	bool destroyed = false;
	bool gravity = false;
	bool grounded = false;

	int texID = -1;

	Character* character = nullptr;

	///////////////////////////

	GameObject();

	void drawGameObject(GameObject* parameters);

	void moveGameObject(float dx, float dy, std::vector<GameObject*> wo);
	//    void updateGameObject(float dt, std::vector<GameObject*> wo);

	void drawHitBox();

	void applyForce(float forceX, float forceY);

	bool checkGrounded(std::vector<GameObject*> wo);
	bool checkCollision(GameObject* other, float cx, float cy);
};

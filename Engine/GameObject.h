#pragma once

#include <typeindex>
#include <unordered_map>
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
	std::vector<ComponentID> components;
	std::unordered_map<std::type_index, ComponentID> componentTypeMap;
	Registry<Component, ComponentID>& componentRegistry;

	std::string name; 
	std::vector<ObjectID> childrenIDs;
	TransformComponent* transform = nullptr;

	GameObject(Registry<Component, ComponentID>&);

	
	template<typename T>
	T* getComponent() {
		auto it = componentTypeMap.find(typeid(T));
		if (it != componentTypeMap.end()) {
			return dynamic_cast<T*>(componentRegistry.tryGet(it->second));
		}
		return nullptr;
	}

	vector<ComponentID>& getAllComponents() {
		return components;
	}


	template<typename T>
	ComponentID addComponent(std::unique_ptr<T> component) {
		if (!component) {
        		throw std::invalid_argument("addComponent received null component");
    		}

		ComponentID id = componentRegistry.add(std::move(component));
		T* ptr = static_cast<T*>(componentRegistry.tryGet(id));

		ptr->owner = this;

		componentTypeMap[typeid(T)] = id;
		components.push_back(id);

    		if constexpr (std::is_same_v<T, TransformComponent>) {
        		transform = ptr;
    		}

		return id;
	}
 
	void addChild(ObjectID childID) {
		childrenIDs.push_back(childID);
	}


	void start() {
		for (ComponentID id : components) {
			auto* comp = componentRegistry.tryGet(id);

			if(comp) 
				comp->start();
			else
				cout << "Could not start component " << typeid(comp).name() << endl;
		}
	}


	void update(float dt) {
		for (ComponentID id: components ) {
			auto* comp = componentRegistry.tryGet(id);

			if(comp) 
				comp->update(dt);
			else
				cout << "Could not update component " << typeid(comp).name() << endl;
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

	void drawGameObject(GameObject* parameters);

	void moveGameObject(float dx, float dy, std::vector<GameObject*> wo);
	//    void updateGameObject(float dt, std::vector<GameObject*> wo);

	void drawHitBox();

	void applyForce(float forceX, float forceY);

	bool checkGrounded(std::vector<GameObject*> wo);
	bool checkCollision(GameObject* other, float cx, float cy);
};

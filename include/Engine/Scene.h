#pragma once
#include "registry.h"
#include "glm/glm.hpp"
#include <stdexcept>

class Component;
class GameObjectPrefab;
class GameObject;

class Scene {
public:
	Registry<GameObject, ObjectID> gameObjectRegistry;
	Registry<Component, ComponentID> componentRegistry;
	Registry<GameObjectPrefab, PrefabID> prefabRegistry;

	//for use only updating logic part of the engine, not rendering
	void update(float deltaTime);

	//start logic components, game objects, etc
	void start();

	ObjectID createGameObject();

	ObjectID loadGameObjectFromPrefab(GameObjectPrefab* prefab, glm::vec2 pos);

	ObjectID addGameObject(GameObject* obj);

	GameObject* getGameObject(ObjectID id);

	const std::unordered_map<ObjectID, std::unique_ptr<GameObject>>& getAllGameObjects();

	GameObject* getGameObjectAt(glm::vec2& pos);


	template<typename T>
	ComponentID registerComponent(std::unique_ptr<T> component) {
		if (!component) {
        		throw std::invalid_argument("addComponent received null component");
    		}

		ComponentID id = componentRegistry.add(std::move(component));

		return id;
	}

	Component* getComponent(ComponentID id);


};

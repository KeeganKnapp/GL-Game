#pragma once
#include "Engine/Component.h"
#include "registry.h"
#include "glm/glm.hpp"
#include <functional>
#include <stdexcept>
#include <typeindex>

class Component;
class GameObjectPrefab;
class GameObject;
class InputManager;

class Scene {
public:
	using GameObjectAddedHandler = std::function<void(ObjectID)>;
	
	bool paused = true;


	//for use only updating logic part of the engine, not rendering
	void update(float deltaTime);

	//start logic components, game objects, etc
	void start();

	void subscribeToGameObjectAdded(GameObjectAddedHandler handler);

	void setInputManager(InputManager& inp);

	ObjectID createGameObject();

	ObjectID loadGameObjectFromPrefab(GameObjectPrefab* prefab, glm::vec2 pos);

	ObjectID addGameObject(GameObject* obj);

	GameObject* getGameObject(ObjectID id);

	std::vector<ObjectID> getAllGameObjects();

	GameObject* getGameObjectAt(glm::vec2& pos);


	template<typename T>
	ComponentID registerComponent(std::unique_ptr<T> component) {
		if (!component) {
        		throw std::invalid_argument("addComponent received null component");
    		}

		ComponentID id = componentRegistry.add(std::move(component));
		
		componentTypeMap[typeid(T)].push_back(id);	

		return id;
	}

	
	Component* getComponent(ComponentID id);


	template<typename T>
	std::vector<ComponentID> getAllTComponents() {
		return componentTypeMap[typeid(T)];
	}

	
	template<typename T>
	bool isComponentOfType(ComponentID id) {
		Component* comp = getComponent(id);
		return typeid(*comp) == typeid(T);

	}


private:
	Registry<GameObject, ObjectID> gameObjectRegistry;
	Registry<Component, ComponentID> componentRegistry;
	Registry<GameObjectPrefab, PrefabID> prefabRegistry;


	InputManager* inputManager;

	std::vector<GameObjectAddedHandler> gameObjectAddedHandlers;	
	std::unordered_map<std::type_index, std::vector<ComponentID>> componentTypeMap;

	void notifyGameObjectAdded(ObjectID id);
};

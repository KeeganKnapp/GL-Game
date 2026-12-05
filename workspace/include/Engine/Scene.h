#pragma once
#include "Engine/Component.h"
#include "registry.h"
#include <GL/gl.h>
#include <functional>
#include <glm/ext/vector_float2.hpp>
#include <stdexcept>
#include <typeindex>

class Component;
class GameObjectPrefab;
class GameObject;
class InputManager;

class Scene {
public:
	using GameObjectAddedHandler = std::function<void(ObjectID)>;
	using json = nlohmann::json_abi_v3_12_0::json;
	
	bool paused = true;

	//deserialize json scene into game object prefabs
	static std::vector<GameObjectPrefab> deserializeIntoPrefabs(json jsonScene, std::unordered_map<std::string, GLuint>& textures);

	//load a scene from disk json file
	static Scene loadSceneFromFile(const std::string& filepath, std::unordered_map<std::string, GLuint>& textures);

	//create new scene from json
	static Scene deserializeToNewScene(json jsonScene, std::unordered_map<std::string, GLuint>& textures);


	json serializeGameObject(ObjectID id);

	//serialize json into this scene
	void deserializeInto(json jsonScene, std::unordered_map<std::string, GLuint>& textures);

	//clear scene objects (components, game objects)
	void clear();

	void saveScene(const std::string& filepath);

	static void saveJsonScene(json sceneJson, const std::string& filepath);

	json serializeScene();

	//for use only updating logic part of the engine, not rendering
	void update(float deltaTime);

	//start logic components, game objects, etc
	void start();

	void subscribeToGameObjectAdded(GameObjectAddedHandler handler);

	void setInputManager(InputManager& inp);

	ObjectID loadGameObjectFromPrefab(GameObjectPrefab* prefab, glm::vec2 pos);

	ObjectID addGameObject(GameObject* obj);

	GameObject* tryGetGameObject(ObjectID id);

	GameObject& getGameObject(ObjectID id);

	std::vector<ObjectID> getAllGameObjects();

	std::vector<ComponentID> getAllComponents();

	ObjectID getGameObjectAt(glm::vec2& pos);


	template<typename T>
	ComponentID registerComponent(std::unique_ptr<T> component) {
		if (!component) {
        		throw std::invalid_argument("addComponent received null component");
    		}

		ComponentID id = componentRegistry.add(std::move(component));
		
		componentTypeMap[typeid(T)].push_back(id);	

		return id;
	}

	
	Component* tryGetComponent(ComponentID id);

	Component& getComponent(ComponentID id);


	template<typename T>
	std::vector<ComponentID> getAllTComponents() {
		return componentTypeMap[typeid(T)];
	}

	
	template<typename T>
	bool isComponentOfType(ComponentID id) {
		Component* comp = tryGetComponent(id);
		return typeid(*comp) == typeid(T);

	}

	void removeGameObject(ObjectID id);

	void removeComponent(ComponentID id);

	void setSelectedGameObject(ObjectID id) {
		selectedObjectID = id;
	}

	


private:
	Registry<GameObject, ObjectID> gameObjectRegistry;
	Registry<Component, ComponentID> componentRegistry;
	Registry<GameObjectPrefab, PrefabID> prefabRegistry;


	InputManager* inputManager;

	ObjectID selectedObjectID = 0;

	std::vector<GameObjectAddedHandler> gameObjectAddedHandlers;	
	std::unordered_map<std::type_index, std::vector<ComponentID>> componentTypeMap;

	void notifyGameObjectAdded(ObjectID id);
};

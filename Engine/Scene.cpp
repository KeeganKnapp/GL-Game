#include "Engine/Scene.h"
#include "Components/CameraComponent.h"
#include "Components/CharacterRendererComponent.h"
#include "Components/EnemyComponent.h"
#include "Components/RendererComponent.h"
#include "Editor/GameObjectPrefab.h"
#include "Engine/GameObject.h"
#include "Editor/GameObjectFactory.h"
#include "Input/InputManager.h"
#include "Components/ControlsComponent.h"
#include "nlohmann/json.hpp"
#include <fstream>
#include <iostream>


void Scene::saveScene(const std::string& filepath) {
	json sceneJson = serializeScene();

	std::ofstream file(filepath);

	if (!file.is_open()) {
		throw std::runtime_error("Could not open scene file for saving: " + filepath);
	}

	file << sceneJson.dump(4);

}


void Scene::saveJsonScene(json sceneJson, const std::string& filepath) {
	std::ofstream file(filepath);

	if (!file.is_open()) {
		throw std::runtime_error("Could not open scene file for saving: " + filepath);
	}

	file << sceneJson.dump(4);
}

json Scene::serializeGameObject(ObjectID id) {
	json objJson;
	GameObject* obj = tryGetGameObject(id);
	if(!obj) return objJson;

	objJson["id"] = id;
	objJson["name"] = obj->name;
	objJson["repeat"] = {obj->repeatX, obj->repeatY};
	objJson["isSolid"] = obj->isSolid;

	objJson["transform"] = {
		{"position", { obj->transform.pos.x, obj->transform.pos.y }},
		{"rotation", obj->transform.rotation},
		{"scale", { obj->transform.scale.x, obj->transform.scale.y }}
	};

	objJson["components"] = json::array();

	for (ComponentID compID : obj->components) {
		Component* comp = tryGetComponent(compID);

		if (!comp) {
			continue;
		}

		objJson["components"].push_back(comp->serialize());
	}

	return objJson;
}

static float jsonArrayFloat(const json& arr, size_t index, float fallback) {
	if (!arr.is_array() || arr.size() <= index || arr[index].is_null()) {
		return fallback;
	}

	return arr[index].get<float>();
}

std::vector<GameObjectPrefab> Scene::deserializeIntoPrefabs(
	json jsonScene,
	std::unordered_map<std::string, GLuint>& textures
) {
	std::vector<GameObjectPrefab> gameObjectPrefabs;

	if (!jsonScene.contains("gameObjects") || !jsonScene["gameObjects"].is_array()) {
		return gameObjectPrefabs;
	}

	for (const auto& objJson : jsonScene["gameObjects"]) {
		if (!objJson.is_object()) {
			continue;
		}

		GameObjectPrefab prefab;

		prefab.name = objJson.value("name", "GameObject");
		prefab.isSolid = objJson.value("isSolid", false);

		const json repeat = objJson.contains("repeat") ? objJson["repeat"] : json::array();
		prefab.repeatX = jsonArrayFloat(repeat, 0, 1.0f);
		prefab.repeatY = jsonArrayFloat(repeat, 1, 1.0f);

		if (objJson.contains("transform") && objJson["transform"].is_object()) {
			prefab.transform.emplace();

			const auto& tJson = objJson["transform"];

			const json pos = tJson.contains("position") ? tJson["position"] : json::array();
			prefab.transform->pos.x = jsonArrayFloat(pos, 0, 0.0f);
			prefab.transform->pos.y = jsonArrayFloat(pos, 1, 0.0f);

			const json scale = tJson.contains("scale") ? tJson["scale"] : json::array();
			prefab.transform->scale.x = jsonArrayFloat(scale, 0, 1.0f);
			prefab.transform->scale.y = jsonArrayFloat(scale, 1, 1.0f);

			prefab.transform->rotation = tJson.value("rotation", 0.0f);
		}

		if (objJson.contains("components") && objJson["components"].is_array()) {
			for (const auto& compJson : objJson["components"]) {
				if (!compJson.is_object()) {
					continue;
				}

				std::string type = compJson.value("type", "");

				if (type == "CameraComponent") {
					prefab.camera.emplace();

					const json pos = compJson.contains("pos") ? compJson["pos"] : json::array();
					prefab.camera->pos.x = jsonArrayFloat(pos, 0, 0.0f);
					prefab.camera->pos.y = jsonArrayFloat(pos, 1, 0.0f);

					const json scale = compJson.contains("scale") ? compJson["scale"] : json::array();
					prefab.camera->scale.x = jsonArrayFloat(scale, 0, 1.0f);
					prefab.camera->scale.y = jsonArrayFloat(scale, 1, 1.0f);

					prefab.camera->rotation = compJson.value("rotation", 0.0f);
				}
				else if (type == "CharacterRendererComponent") {
					if (compJson.contains("root") && !compJson["root"].is_null()) {
						prefab.characterRenderer.emplace();

						Bone* root = Bone::deserializeBone(compJson["root"], nullptr);

						if (root) {
							std::vector<Bone*> bonesList;
							root->collectBones(bonesList);

							for (Bone* bone : bonesList) {
								if (!bone) continue;

								std::string texName = bone->textureName;

								if (textures.contains(texName)) {
									bone->tex = textures[texName];
								} else {
									bone->tex = -1;
								}
							}

							prefab.characterRenderer->root = root;
						}
					}
				}
				else if (type == "EnemyComponent") {
					prefab.enemy.emplace();	
				}
				else if (type == "ControlsComponent") {
					prefab.controls.emplace();
				}
				else if (type == "PhysicsComponent") {
					prefab.physics.emplace();

					prefab.physics->mass = compJson.value("mass", 1.0f);
					prefab.physics->useGravity = compJson.value("use_gravity", true);
				}
				else if (type == "RendererComponent") {
					prefab.renderer.emplace();

					prefab.renderer->textureName = compJson.value("texture_name", "");

					if (textures.contains(prefab.renderer->textureName)) {
						prefab.renderer->texID = textures[prefab.renderer->textureName];
					} else {
						prefab.renderer->texID = -1;
					}
				}
			}
		}

		gameObjectPrefabs.push_back(prefab);
	}

	return gameObjectPrefabs;
}

Scene Scene::deserializeToNewScene(json jsonScene, std::unordered_map<std::string, GLuint>& textures) {
	Scene scene;


	for(GameObjectPrefab prefab : deserializeIntoPrefabs(jsonScene, textures))
		GameObjectFactory::create(prefab, scene); 

	std::cout << "created scene with object count: " << scene.getAllGameObjects().size() << "\n";

	return scene;
}

void Scene::clear() {
	gameObjectRegistry.clear();
	componentRegistry.clear();	
	prefabRegistry.clear();	
}

void Scene::deserializeInto(json jsonScene, std::unordered_map<std::string, GLuint>& textures) {
	clear();	

	for(GameObjectPrefab prefab : deserializeIntoPrefabs(jsonScene, textures)) {
		GameObjectFactory::create(prefab, *this); 
	}

	start();
}

json Scene::serializeScene() {
	using json = nlohmann::json_abi_v3_12_0::json;
	json sceneJson;

	sceneJson["version"] = 1;
	sceneJson["gameObjects"] = json::array();

	for (auto& [id, gameObjectPtr] : gameObjectRegistry.getAll()) {
		sceneJson["gameObjects"].push_back(serializeGameObject(id));
	}
	return sceneJson;
}

Scene Scene::loadSceneFromFile(const std::string& filepath, std::unordered_map<std::string, GLuint>& textures) {
	using json = nlohmann::json_abi_v3_12_0::json;
	std::ifstream file(filepath);


	json jsonScene;

	if (file.is_open()) {
		file >> jsonScene;
	}

	return deserializeToNewScene(jsonScene, textures);
}

//for use only updating logic part of the engine, not rendering
void Scene::update(float deltaTime) {

	for (auto& [id, objPtr] : componentRegistry.getAll()) {
		if(isComponentOfType<ControlsComponent>(id) && inputManager) {
			ControlsComponent* controls = dynamic_cast<ControlsComponent*>(objPtr.get());
			controls->update(deltaTime, *inputManager);
		}

		if(isComponentOfType<EnemyComponent>(id)) {
			std::vector<ControlsComponent*> allControls;

			for(auto id : getAllTComponents<ControlsComponent>()) {
				ControlsComponent* controls = dynamic_cast<ControlsComponent*>(tryGetComponent(id));
				if(controls)
					allControls.push_back(controls);
			}

			EnemyComponent* enemy = dynamic_cast<EnemyComponent*>(objPtr.get());
			enemy->update(deltaTime, allControls);
		}

		if(isComponentOfType<CharacterRendererComponent>(id) && inputManager) {
			CharacterRendererComponent* controls = dynamic_cast<CharacterRendererComponent*>(objPtr.get());
			controls->update(deltaTime, *this);
		}

		objPtr.get()->update(deltaTime);

	}
}

//start logic components, game objects, etc
void Scene::start() {
	for (auto& [id, objPtr] : componentRegistry.getAll()) {
		Component* comp = objPtr.get();
		comp->start();
	}	

}

void Scene::subscribeToGameObjectAdded(GameObjectAddedHandler handler) {
	gameObjectAddedHandlers.push_back(handler);	
}

void Scene::setInputManager(InputManager& inp) {
	inputManager = &inp;
}




ObjectID Scene::loadGameObjectFromPrefab(GameObjectPrefab* prefab, glm::vec2 pos) {
	ObjectID id = GameObjectFactory::create(*prefab, *this);	
	auto gobj = getGameObject(id);
	gobj.transform.pos = pos;
	return id;
}

ObjectID Scene::addGameObject(GameObject* obj) {
	std::unique_ptr<GameObject> uptr(obj);	
	ObjectID id = gameObjectRegistry.add(std::move(uptr));
	notifyGameObjectAdded(id);
	return id;
}

GameObject* Scene::tryGetGameObject(ObjectID id) {
	return gameObjectRegistry.tryGet(id);
}

GameObject& Scene::getGameObject(ObjectID id) {
	return gameObjectRegistry.get(id);

}

std::vector<ObjectID> Scene::getAllGameObjects() {
	std::vector<ObjectID> ids;
	for(const auto& [id, ptr] : gameObjectRegistry.getAll()) {
		ids.push_back(id);	
	}

	return ids;
}

std::vector<ComponentID> Scene::getAllComponents() {
	std::vector<ComponentID> ids;
	for(const auto& [id, ptr] : componentRegistry.getAll()) {
		ids.push_back(id);	
	}

	return ids;
}

ObjectID Scene::getGameObjectAt(glm::vec2& pos) {
	for(auto& [id, objPtr] : gameObjectRegistry.getAll()) {
		GameObject* obj = objPtr.get();

		if(!obj->getComponent<RendererComponent>() && !obj->getComponent<CharacterRendererComponent>()) continue;


		float px = obj->transform.pos.x;
		float py = obj->transform.pos.y;
		float sx = obj->transform.scale.x;
		float sy = obj->transform.scale.y;

		if(pos.x > px - sx/2 && pos.x < px + sx/2 &&
			pos.y > py - sy/2 && pos.y < py + sy/2)
			return id;
	}

	return 0;
}


Component* Scene::tryGetComponent(ComponentID id) {
	return componentRegistry.tryGet(id);
}


Component& Scene::getComponent(ComponentID id) {
	return componentRegistry.get(id);
}


void Scene::notifyGameObjectAdded(ObjectID id) {
	for(auto& handler : gameObjectAddedHandlers) {
		if(handler)
			handler(id);
	}

}


void Scene::removeGameObject(ObjectID id) {
	GameObject* gobj = tryGetGameObject(id);

	if(!gobj) return;

	for(ComponentID compId : gobj->getAllComponents()) {
		removeComponent(compId);	
	}

	gameObjectRegistry.remove(id);
}


void Scene::removeComponent(ComponentID id) {
	componentRegistry.remove(id);
}

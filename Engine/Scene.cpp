#include "Engine/Scene.h"
#include "Components/CameraComponent.h"
#include "Engine/GameObject.h"
#include "Editor/GameObjectFactory.h"


	//for use only updating logic part of the engine, not rendering
	void Scene::update(float deltaTime) {
		for (auto& [id, objPtr] : componentRegistry.getAll()) {
			Component* comp = objPtr.get();
			comp->update(deltaTime);
		}
	}

	//start logic components, game objects, etc
	void Scene::start() {
		for (auto& [id, objPtr] : componentRegistry.getAll()) {
			Component* comp = objPtr.get();
			comp->start();
		}	

	}


	ObjectID Scene::createGameObject() {
		auto uptr = std::make_unique<GameObject>(*this);
		return gameObjectRegistry.add(std::move(uptr));
	}

	ObjectID Scene::loadGameObjectFromPrefab(GameObjectPrefab* prefab, glm::vec2 pos) {
		GameObject* obj = GameObjectFactory::create(*prefab, *this);	
		obj->transform->pos = pos;
		return addGameObject(obj);
	}

	ObjectID Scene::addGameObject(GameObject* obj) {
		std::unique_ptr<GameObject> uptr(obj);	
		return gameObjectRegistry.add(std::move(uptr));
	}

	GameObject* Scene::getGameObject(ObjectID id) {
		return gameObjectRegistry.tryGet(id);
	}

	const std::unordered_map<ObjectID, std::unique_ptr<GameObject>>& Scene::getAllGameObjects() {
		return gameObjectRegistry.getAll();
	}

	GameObject* Scene::getGameObjectAt(glm::vec2& pos) {
		for(auto& [id, objPtr] : gameObjectRegistry.getAll()) {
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


	Component* Scene::getComponent(ComponentID id) {
		return componentRegistry.tryGet(id);
	}



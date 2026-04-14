#include "registry.h"
#include "Editor/GameObjectPrefab.h"
#include "Engine/Component.h"
#include "Rendering/RenderEngine.h"

class Scene {
public:
	Registry<GameObject, ObjectID> gameObjectRegistry;
	Registry<Component, ComponentID> componentRegistry;
	Registry<GameObjectPrefab, PrefabID> prefabRegistry;




	Scene() = default;

	//for use only updating logic part of the engine, not rendering
	void update(float deltaTime) {
		for (auto& [id, objPtr] : componentRegistry.getAll()) {
			Component* comp = objPtr.get();
			comp->update(deltaTime);
		}
	}

	//start logic components, game objects, etc
	void start() {
		for (auto& [id, objPtr] : componentRegistry.getAll()) {
			Component* comp = objPtr.get();
			comp->start();
		}	

	}


	ObjectID createGameObject() {
		auto uptr = std::make_unique<GameObject>(componentRegistry);
		return gameObjectRegistry.add(std::move(uptr));
	}

	ObjectID loadGameObjectFromPrefab(GameObjectPrefab* prefab, glm::vec2 pos) {
		GameObject* obj = GameObjectFactory::create(*prefab, componentRegistry);	
		obj->transform->pos = pos;
		return addGameObject(obj);
	}

	ObjectID addGameObject(GameObject* obj) {
		std::unique_ptr<GameObject> uptr(obj);	
		return gameObjectRegistry.add(std::move(uptr));
	}

	GameObject* getGameObject(ObjectID id) {
		return gameObjectRegistry.tryGet(id);
	}

	auto& getAllGameObjects() {
		return gameObjectRegistry.getAll();
	}

	GameObject* getGameObjectAt(glm::vec2& pos) {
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

	template<typename T>
	ComponentID registerComponent(std::unique_ptr<T> component) {
		if (!component) {
        		throw std::invalid_argument("addComponent received null component");
    		}

		ComponentID id = componentRegistry.add(std::move(component));
	}

	Component* getComponent(ComponentID id) {
		return componentRegistry.tryGet(id);
	}


};

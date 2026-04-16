#include "Engine/Scene.h"
#include "Components/CameraComponent.h"
#include "Components/CharacterRendererComponent.h"
#include "Components/RendererComponent.h"
#include "Engine/GameObject.h"
#include "Editor/GameObjectFactory.h"
#include "Input/InputManager.h"
#include "Components/ControlsComponent.h"




//for use only updating logic part of the engine, not rendering
void Scene::update(float deltaTime) {

	for (auto& [id, objPtr] : componentRegistry.getAll()) {

		if(!paused) {
			if(isComponentOfType<ControlsComponent>(id) && inputManager) {
				ControlsComponent* comp = dynamic_cast<ControlsComponent*>(objPtr.get());

				comp->addInputAction(InputAction::Default);

				if(inputManager->isKeyDown('a'))
					comp->addInputAction(InputAction::WalkLeft);
				if(inputManager->isKeyDown('d'))
					comp->addInputAction(InputAction::WalkRight);
				if(inputManager->isKeyDown(' '))
					comp->addInputAction(InputAction::Jump)	;
			}
			objPtr.get()->update(deltaTime);
		}
		else {
			if(isComponentOfType<CameraComponent>(id) && objPtr.get()) {
				CameraComponent* comp = dynamic_cast<CameraComponent*>(objPtr.get());

				if(comp->editorCamera) {
					if(inputManager->isKeyDown('a'))
						comp->pos.x -= 10;
					if(inputManager->isKeyDown('d'))
						comp->pos.x += 10;
					if(inputManager->isKeyDown('w'))
						comp->pos.y -= 10;
					if(inputManager->isKeyDown('s'))
						comp->pos.y += 10;
				}

			}
		}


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


ObjectID Scene::createGameObject() {
	GameObject* ptr = new GameObject(*this);
	return addGameObject(ptr);
}

ObjectID Scene::loadGameObjectFromPrefab(GameObjectPrefab* prefab, glm::vec2 pos) {
	GameObject* obj = GameObjectFactory::create(*prefab, *this);	
	obj->transform->pos = pos;
	return addGameObject(obj);
}

ObjectID Scene::addGameObject(GameObject* obj) {
	std::unique_ptr<GameObject> uptr(obj);	
	ObjectID id = gameObjectRegistry.add(std::move(uptr));
	notifyGameObjectAdded(id);
	return id;
}

GameObject* Scene::getGameObject(ObjectID id) {
	return gameObjectRegistry.tryGet(id);
}


std::vector<ObjectID> Scene::getAllGameObjects() {
	std::vector<ObjectID> ids;
	for(const auto& [id, ptr] : gameObjectRegistry.getAll()) {
		ids.push_back(id);	
	}

	return ids;
}

GameObject* Scene::getGameObjectAt(glm::vec2& pos) {
	for(auto& [id, objPtr] : gameObjectRegistry.getAll()) {
		GameObject* obj = objPtr.get();
		auto* transform = obj->getComponent<TransformComponent>();
		auto* camera = obj->getComponent<CameraComponent>();

		if(!obj->getComponent<RendererComponent>() && !obj->getComponent<CharacterRendererComponent>()) continue;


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


void Scene::notifyGameObjectAdded(ObjectID id) {
	for(auto& handler : gameObjectAddedHandlers) {
		if(handler)
			handler(id);
	}

}

#include "Editor/GameObjectFactory.h"
#include "Components/ControlsComponent.h"
#include "Editor/GameObjectPrefab.h"
#include "Engine/GameObject.h"
#include "Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/CameraComponent.h"
#include "Components/RendererComponent.h"
#include "Components/CharacterRendererComponent.h"


#include <stdexcept>

GameObject* GameObjectFactory::create(
	const GameObjectPrefab& prefab,
	Scene& scene
) {
	ObjectID id = scene.createGameObject();
	GameObject* obj = scene.getGameObject(id);

	obj->name = prefab.name;
	obj->repeatX = prefab.repeatX;
	obj->repeatY = prefab.repeatY;
	obj->isSolid = prefab.isSolid;


	//configure transform
	if (prefab.transform.has_value()) {
		applyTransformPrefab(*obj, *prefab.transform);
	}

	if (prefab.physics.has_value()) {
		applyPhysicsPrefab(*obj, *prefab.physics);
	}

	if (prefab.renderer.has_value()) {
		applyRendererPrefab(*obj, *prefab.renderer);
	}

	if (prefab.characterRenderer.has_value()) {
		applyCharacterRendererPrefab(*obj, *prefab.characterRenderer);
	}

	if (prefab.camera.has_value()) {
		applyCameraPrefab(*obj, *prefab.camera);
	}

	if(prefab.controls.has_value()) {
		std::cout << "adding controls component" << std::endl;
		applyControlsPrefab(*obj, *prefab.controls);
	}

	return obj;
}

void GameObjectFactory::applyTransformPrefab(GameObject& obj, const TransformPrefab& prefab) {
	if (!obj.transform) {
		throw std::runtime_error("GameObject has no TransformComponent");
	}

	obj.transform->setOwner(&obj);
	obj.transform->pos = prefab.pos;
	obj.transform->scale = prefab.scale;
	obj.transform->rotation = prefab.rotation;
}

void GameObjectFactory::applyPhysicsPrefab(GameObject& obj, const PhysicsPrefab& prefab) {
	ComponentID id = obj.addNewComponent<PhysicsComponent>();
	auto physics = obj.getComponent<PhysicsComponent>();

	physics->setOwner(&obj);
	physics->useGravity = prefab.useGravity;
	physics->grounded = prefab.grounded;
	physics->mass = prefab.mass;
}

void GameObjectFactory::applyRendererPrefab(GameObject& obj, const RendererPrefab& prefab) {
	ComponentID id = obj.addNewComponent<RendererComponent>();
	auto renderer = obj.getComponent<RendererComponent>();

	renderer->setTexture(prefab.texID);
	renderer->setOwner(&obj);
}

void GameObjectFactory::applyCharacterRendererPrefab(GameObject& obj, const CharacterRendererPrefab& prefab) {
	ComponentID id = obj.addNewComponent<CharacterRendererComponent>();
	auto renderer = obj.getComponent<CharacterRendererComponent>();

	renderer->setRoot(prefab.root);
	renderer->setOwner(&obj);
}

void GameObjectFactory::applyCameraPrefab(GameObject& obj, const CameraPrefab& prefab) {
	ComponentID id = obj.addNewComponent<CameraComponent>();
	auto camera = obj.getComponent<CameraComponent>();

	camera->setOwner(&obj);
	camera->pos = prefab.pos;
	camera->scale = prefab.scale;
	camera->rotation = prefab.rotation;
}

void GameObjectFactory::applyControlsPrefab(GameObject& obj, const ControlsPrefab& prefab) {
	ComponentID id = obj.addNewComponent<ControlsComponent>();
}

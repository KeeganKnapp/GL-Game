#include "Editor/GameObjectFactory.h"
#include "Components/CameraComponent.h"
#include "Components/ControlsComponent.h"
#include "Components/EnemyComponent.h"
#include "Editor/GameObjectPrefab.h"
#include "Engine/GameObject.h"
#include "Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/RendererComponent.h"
#include "Components/CharacterRendererComponent.h"
#include "Editor/ComponentFactory.h"
#include <iostream>

ObjectID GameObjectFactory::create(const GameObjectPrefab& prefab, Scene& scene) {
	if (!prefab.transform.has_value()) {
		std::cout << "Prefab missing transform\n";
		return 0;
	}

	ComponentID transformId = ComponentFactory::createComponent(
		ComponentType::Transform,
		scene,
		nullptr,
		&prefab.transform.value()
	);

	auto& transform =
		dynamic_cast<TransformComponent&>(scene.getComponent(transformId));

	GameObject* obj = new GameObject(transform);


	transform.owner = obj; // IMPORTANT if TransformComponent has owner

	obj->addComponent<TransformComponent>(transformId);

	obj->name = prefab.name;
	obj->repeatX = prefab.repeatX;
	obj->repeatY = prefab.repeatY;
	obj->isSolid = prefab.isSolid;

	if (prefab.physics.has_value()) {
		ComponentID id = ComponentFactory::createComponent(
			ComponentType::Physics, scene, obj, &prefab.physics.value());
		obj->addComponent<PhysicsComponent>(id);
	}

	if (prefab.renderer.has_value()) {
		ComponentID id = ComponentFactory::createComponent(
			ComponentType::Renderer, scene, obj, &prefab.renderer.value());
		obj->addComponent<RendererComponent>(id);
	}

	if (prefab.characterRenderer.has_value()) {
		ComponentID id = ComponentFactory::createComponent(
			ComponentType::CharacterRenderer, scene, obj, &prefab.characterRenderer.value());
		obj->addComponent<CharacterRendererComponent>(id);
	}

	if (prefab.camera.has_value()) {
		ComponentID id = ComponentFactory::createComponent(
			ComponentType::Camera, scene, obj, &prefab.camera.value());
		obj->addComponent<CameraComponent>(id);
	}

	if (prefab.controls.has_value()) {
		ComponentID id = ComponentFactory::createComponent(
			ComponentType::Controls, scene, obj, &prefab.controls.value());
		obj->addComponent<ControlsComponent>(id);
	}

	if (prefab.enemy.has_value()) {
		ComponentID id = ComponentFactory::createComponent(
			ComponentType::Enemy, scene, obj, &prefab.enemy.value());
		obj->addComponent<EnemyComponent>(id);
	}

	ObjectID objId = scene.addGameObject(obj);

	return objId;
}

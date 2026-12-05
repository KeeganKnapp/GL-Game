#include "Editor/ComponentFactory.h"
#include "Components/CameraComponent.h"
#include "Components/CharacterRendererComponent.h"
#include "Components/ControlsComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/EnemyComponent.h"
#include "Components/RendererComponent.h"
#include "Editor/GameObjectPrefab.h"
#include "Engine/GameObject.h"


ComponentID ComponentFactory::createComponent(
	ComponentType type,
	Scene& scene,
	GameObject* gobj,
	const ComponentPrefab* prefab
) {
	switch(type) {
		case(ComponentType::Camera): {
			return createCameraPrefab(
				scene,
				gobj,
				dynamic_cast<const CameraPrefab*>(prefab)
			     );
		}
		case(ComponentType::CharacterRenderer): {
			return createCharacterRendererPrefab(
				scene,
				gobj,
				dynamic_cast<const CharacterRendererPrefab*>(prefab)
			);
		}
		case(ComponentType::Physics): {
			return createPhysicsPrefab(scene, 
			      	gobj,
				dynamic_cast<const PhysicsPrefab*>(prefab)
			);
		}
		case(ComponentType::Renderer): {
			return createRendererPrefab(
				scene,
				gobj,
				dynamic_cast<const RendererPrefab*>(prefab)
       			);
		}
		case(ComponentType::Transform): {
			return createTransformPrefab(
				scene,
				gobj,
				dynamic_cast<const TransformPrefab*>(prefab)
			);
		}
		case(ComponentType::Controls): {
			return createControlsPrefab(
				scene,
				gobj,
				dynamic_cast<const ControlsPrefab*>(prefab)
			);
		}
		case(ComponentType::Enemy): {
			return createEnemyPrefab(
				scene,
				gobj,
				dynamic_cast<const EnemyPrefab*>(prefab)
			);
		}

	}

	return 0;
}


ComponentID ComponentFactory::createTransformPrefab(Scene& scene, GameObject* gobj, const TransformPrefab* prefabPtr) {
	auto transform = std::make_unique<TransformComponent>(gobj);
	

	if(prefabPtr) {
		//auto prefab = dynamic_cast<TransformPrefab*>(*prefabPtr);
		auto prefab = prefabPtr;
		transform->pos = prefab->pos;
		transform->scale = prefab->scale;
		transform->rotation = prefab->rotation;
	}


	ComponentID id = scene.registerComponent<TransformComponent>(std::move(transform));
	return id;
}

ComponentID ComponentFactory::createPhysicsPrefab(Scene& scene, GameObject* gobj, const PhysicsPrefab* prefabPtr) {
	auto physics = std::make_unique<PhysicsComponent>(gobj);



	if(prefabPtr && physics) {
		//auto prefab = dynamic_cast<PhysicsPrefab*>(*prefabPtr);

		auto prefab = prefabPtr;
		physics->useGravity = prefab->useGravity;
		physics->grounded = prefab->grounded;
		physics->mass = prefab->mass;
		physics->velocity = glm::vec2(0,0);
		physics->acceleration = glm::vec2(0,0);
	}



	ComponentID id = scene.registerComponent(std::move(physics));
	return id;
}

ComponentID ComponentFactory::createRendererPrefab(Scene& scene, GameObject* gobj, const RendererPrefab* prefabPtr) {
	auto renderer = std::make_unique<RendererComponent>(gobj);


	if(prefabPtr) {
		//auto prefab = dynamic_cast<RendererPrefab*>(*prefabPtr);

		auto prefab = prefabPtr;
		renderer->setTexture(prefab->texID);
		renderer->textureName = prefab->textureName;
	}


	ComponentID id = scene.registerComponent(std::move(renderer));
	return id;
}

ComponentID ComponentFactory::createCharacterRendererPrefab(Scene& scene, GameObject* gobj, const CharacterRendererPrefab* prefabPtr) {
	auto renderer = std::make_unique<CharacterRendererComponent>(gobj);

	if(prefabPtr) {

		auto prefab = prefabPtr;
		//auto prefab = dynamic_cast<CharacterRendererPrefab*>(*prefabPtr);
		renderer->setRoot(prefab->root);
	}
	
	ComponentID id = scene.registerComponent(std::move(renderer));
	return id;
}

ComponentID ComponentFactory::createCameraPrefab(Scene& scene, GameObject* gobj, const CameraPrefab* prefabPtr) {
	auto camera = std::make_unique<CameraComponent>(gobj);

	if(prefabPtr) {
		
		auto prefab = prefabPtr;
		//auto prefab = dynamic_cast<CameraPrefab*>(*prefabPtr);
		camera->pos = prefab->pos;
		camera->scale = prefab->scale;
		camera->rotation = prefab->rotation;
	}

	ComponentID id = scene.registerComponent(std::move(camera));
	return id;
}

ComponentID ComponentFactory::createControlsPrefab(Scene& scene, GameObject* gobj, const ControlsPrefab* prefabPtr) {
	auto controls = std::make_unique<ControlsComponent>(gobj);

	ComponentID physicsId = gobj->getComponent<PhysicsComponent>();
	PhysicsComponent* physics = dynamic_cast<PhysicsComponent*>(
		scene.tryGetComponent(gobj->getComponent<PhysicsComponent>())
	);

	controls->ownerPhysics = physics;

	ComponentID id = scene.registerComponent(std::move(controls));


	return id;
}

ComponentID ComponentFactory::createEnemyPrefab(Scene& scene, GameObject* gobj, const EnemyPrefab* prefabPtr) {
	auto enemy = std::make_unique<EnemyComponent>(gobj);
	
	ComponentID physicsId = gobj->getComponent<PhysicsComponent>();
	PhysicsComponent* physics = dynamic_cast<PhysicsComponent*>(
		scene.tryGetComponent(gobj->getComponent<PhysicsComponent>())
	);

	if(prefabPtr) {
		//auto prefab = dynamic_cast<TransformPrefab*>(*prefabPtr);
		auto prefab = prefabPtr;
		enemy->ownerPhysics = physics;
	}


	ComponentID id = scene.registerComponent<EnemyComponent>(std::move(enemy));
	return id;
}

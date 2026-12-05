#pragma once


#include "registry.h"

enum class ComponentType;
class TransformPrefab;
class PhysicsPrefab;
class RendererPrefab;
class CharacterRendererPrefab;
class EnemyPrefab;
class CameraPrefab;
class ControlsPrefab;
class ComponentPrefab;
class Component;
class Scene;
class GameObject;


class ComponentFactory {
public:
    static ComponentID createComponent(
	ComponentType,
	Scene&,
	GameObject* obj,
	const ComponentPrefab* prefab = nullptr
    );


private:
    static ComponentID createTransformPrefab(Scene&, GameObject* obj, const TransformPrefab* prefab = nullptr);
    static ComponentID createPhysicsPrefab(Scene&, GameObject* obj, const PhysicsPrefab* prefab = nullptr);
    static ComponentID createRendererPrefab(Scene&, GameObject* obj, const RendererPrefab* prefab = nullptr);
    static ComponentID createCharacterRendererPrefab(Scene&, GameObject* obj, const CharacterRendererPrefab* prefab = nullptr);
    static ComponentID createCameraPrefab(Scene&, GameObject* obj, const CameraPrefab* prefab = nullptr);
    static ComponentID createControlsPrefab(Scene&, GameObject* obj, const ControlsPrefab* prefab = nullptr);
    static ComponentID createEnemyPrefab(Scene&, GameObject* obj, const EnemyPrefab* prefab = nullptr);
};

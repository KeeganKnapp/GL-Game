#pragma once

#include <memory>

class Scene;
class GameObjectPrefab;
class TransformPrefab;
class PhysicsPrefab;
class RendererPrefab;
class CharacterRendererPrefab;
class CameraPrefab;
class ControlsPrefab;
class GameObject;

class GameObjectFactory {
public:
    static GameObject* create(
        const GameObjectPrefab& prefab,
	Scene& scene
    );

private:
    static void applyTransformPrefab(GameObject& obj, const TransformPrefab& prefab);
    static void applyPhysicsPrefab(GameObject& obj, const PhysicsPrefab& prefab);
    static void applyRendererPrefab(GameObject& obj, const RendererPrefab& prefab);
    static void applyCharacterRendererPrefab(GameObject& obj, const CharacterRendererPrefab& prefab);
    static void applyCameraPrefab(GameObject& obj, const CameraPrefab& prefab);
    static void applyControlsPrefab(GameObject& obj, const ControlsPrefab& prefab);
};

#pragma once

#include "registry.h"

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
    static ObjectID create(
        const GameObjectPrefab& prefab,
	Scene& scene
    );

};

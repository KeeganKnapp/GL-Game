#pragma once

#include <memory>

#include "Editor/GameObjectPrefab.h"
#include "Engine/GameObject.h"
#include "Engine/Scene.h"
#include "Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/RendererComponent.h"
#include "Components/CharacterRendererComponent.h"
#include "Components/CameraComponent.h"
#include "registry.h"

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
};

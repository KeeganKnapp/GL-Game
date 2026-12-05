#pragma once

#include <string>
#include <vector>
#include <optional>

#include <GL/gl.h>
#include <glm/glm.hpp>

#include "Editor/ComponentPrefab.h"

class Bone;

struct GameObjectPrefab {
    std::string name = "GameObject";
    float repeatX = 64.0f;
    float repeatY = 64.0f;
    bool isSolid = false;

    std::vector<GameObjectPrefab> children;

    // optional components
	// vector<ComponentPrefab>
    std::optional<TransformPrefab> transform;
    std::optional<PhysicsPrefab> physics;
    std::optional<RendererPrefab> renderer;
    std::optional<CharacterRendererPrefab> characterRenderer;
    std::optional<CameraPrefab> camera;
    std::optional<ControlsPrefab> controls;
    std::optional<EnemyPrefab> enemy;
};




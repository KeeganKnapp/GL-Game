#pragma once

#include <string>
#include <vector>
#include <optional>
#include <memory>

#include <GL/gl.h>
#include <glm/glm.hpp>

class Bone;

struct CameraPrefab {
	glm::vec2 pos{0.0f, 0.0f};
	glm::vec2 scale{1.0f, 1.0f};
	GLfloat rotation = 0.0f;
};

struct CharacterRendererPrefab {
	Bone* root;	
};

struct PhysicsPrefab {
	bool useGravity = false;
	bool grounded = false;
	float mass = 1.0f;
};

struct RendererPrefab {
	GLuint texID;
};

struct TransformPrefab {
	glm::vec2 pos{0.0f, 0.0f};
	glm::vec2 scale{1.0f, 1.0f};
	GLfloat rotation = 0.0f;
};

struct ControlsPrefab {
};

struct GameObjectPrefab {
    std::string name = "GameObject";
    float repeatX = 64.0f;
    float repeatY = 64.0f;
    bool isSolid = false;

    std::vector<GameObjectPrefab> children;

    // optional components
    std::optional<TransformPrefab> transform;
    std::optional<PhysicsPrefab> physics;
    std::optional<RendererPrefab> renderer;
    std::optional<CharacterRendererPrefab> characterRenderer;
    std::optional<CameraPrefab> camera;
    std::optional<ControlsPrefab> controls;
};




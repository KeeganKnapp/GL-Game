#include "Rigging/Bone.h"
#include <GL/gl.h>
#include <glm/ext/vector_float2.hpp>


enum class ComponentType {
	Camera,
	CharacterRenderer,
	Physics,
	Renderer,
	Transform,
	Controls,
	Enemy,
};

struct ComponentPrefab {
	virtual ~ComponentPrefab() = default;
};


struct CameraPrefab : ComponentPrefab {
	glm::vec2 pos;
	glm::vec2 scale;
	GLfloat rotation;

	CameraPrefab(
		glm::vec2 pos = {0.0f, 0.0f},
		glm::vec2 scale = {1.0f, 1.0f},
		GLfloat rotation = 0.0f
	)
		: pos(pos), scale(scale), rotation(rotation) {}
};


struct CharacterRendererPrefab : ComponentPrefab {
	Bone* root;

	CharacterRendererPrefab(Bone* root = nullptr)
	: root(root) {}
};


struct PhysicsPrefab : ComponentPrefab {
	bool useGravity;
	bool grounded;
	float mass;


	PhysicsPrefab(
		bool useGravity = false,
		bool grounded = false,
		float mass = 1.0f
	)
	: useGravity(useGravity), grounded(grounded), mass(mass) {}
};


struct RendererPrefab : ComponentPrefab {
	GLuint texID;
	std::string textureName;

	RendererPrefab(GLuint texID = 0, std::string textureName = "")
	: texID(texID), textureName(textureName) {}
};


struct TransformPrefab : ComponentPrefab {
	glm::vec2 pos;
	glm::vec2 scale;
	GLfloat rotation;

	TransformPrefab(
		glm::vec2 pos = {0.0f, 0.0f},
		glm::vec2 scale = {1.0f, 1.0f},
		GLfloat rotation = 0.0f
	)
		: pos(pos), scale(scale), rotation(rotation) {}
};


struct ControlsPrefab : ComponentPrefab {
	ControlsPrefab() = default;
};


struct EnemyPrefab : ComponentPrefab {
	EnemyPrefab() = default;
};


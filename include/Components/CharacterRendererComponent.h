#pragma once
#include "Rigging/Bone.h"
#include "Engine/Component.h"
#include <GL/glut.h>
#include <GL/freeglut.h>
#include "glm/glm.hpp"
#include <glm/gtc/type_ptr.hpp>

class TransformComponent;

class CharacterRendererComponent : public Component {
	TransformComponent* ownerTransform;

	public:
		Bone* root;	
		glm::vec2 position;

	void setRoot(Bone* rt);

	void setOwner(GameObject* obj) override;

	UIDefinition getUI() override;

	void render();

	void drawAxes();
};

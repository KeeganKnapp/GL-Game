#pragma once
#include "Components/TransformComponent.h"
#include <GL/glut.h>
#include <GL/freeglut.h>

#include "Engine/GameObject.h"


class RendererComponent : public Component {
	public:

		TransformComponent* ownerTransform;
		GLuint texID;

	void setTexture(GLuint id);

	void start() override;

	UIDefinition getUI() override;

	void setOwner(GameObject* obj) override;

	void render();
};

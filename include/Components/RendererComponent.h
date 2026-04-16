#pragma once
#include "Engine/Component.h"
#include <GL/glut.h>
#include <GL/freeglut.h>

class GameObject;
class TransformComponent;
struct UIDefinition;

class RendererComponent : public Component {
	public:

		TransformComponent* ownerTransform;
		GLuint texID;

	void setTexture(GLuint id);

	void start() override;

	UIDefinition getUI() override;

	void setOwner(GameObject* obj) override;

	void render();


	void drawAxes();
};

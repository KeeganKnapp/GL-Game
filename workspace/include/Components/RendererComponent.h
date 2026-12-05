#pragma once
#include "Engine/Component.h"
#include <GL/glut.h>
#include <GL/freeglut.h>

class GameObject;
class TransformComponent;
struct UIDefinition;

class RendererComponent : public Component {
	public:

		GLuint texID;
		std::string textureName = "";


	using Component::Component;

	void setTexture(GLuint id);

	void start() override;

	json serialize() const override;

	std::string getTypeName() const override;



	UIDefinition getUI() override;


	void render();


	void drawAxes();
};

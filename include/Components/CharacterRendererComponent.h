#pragma once
#include "Engine/Scene.h"
#include "Rigging/Bone.h"
#include "Engine/Component.h"
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>

class TransformComponent;

class CharacterRendererComponent : public Component {

	public:
		Bone* root;	
		glm::vec2 position;
		bool flipped = false;


	using Component::Component;

	void setRoot(Bone* rt);

	json serialize() const override;

	std::string getTypeName() const override;

	void update(float dt, Scene& scene);

	UIDefinition getUI() override;

	void render();

	void drawAxes();
};

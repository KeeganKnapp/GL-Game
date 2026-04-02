#pragma once
#include "Engine/Component.h"
#include <GL/gl.h>
#include <glm/glm.hpp>

class CameraComponent : public Component {
	TransformComponent* ownerTransform;

	public:
		glm::vec2 pos{0.0f, 0.0f};
		glm::vec2 scale{1.0f, 1.0f};
		GLfloat rotation = 0.0f;

	void start() override {
		ownerTransform = owner->getComponent<TransformComponent>();
	}

	void update(float dt) override {
		pos = ownerTransform->pos;	
	}

};

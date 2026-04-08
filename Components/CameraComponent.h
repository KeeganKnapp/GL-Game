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


	UIDefinition getUI() override {
		return {
			UIElementType::ExpansionPanel,
			"Camera",
			{
				{UIElementType::Element, "Position: (" + std::to_string(pos.x) + ", " + std::to_string(pos.y) + ")"},
				{UIElementType::Element, "Scale: (" + std::to_string(scale.x) + ", " + std::to_string(scale.y) + ")"},
				{UIElementType::Element, "Rotation: " + std::to_string(rotation)}
			}
		};
	}

};

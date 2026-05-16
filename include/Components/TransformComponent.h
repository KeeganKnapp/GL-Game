#pragma once
#include "Engine/Component.h"
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <string>

class TransformComponent : public Component {
	public:
		glm::vec2 pos{0.0f, 0.0f};
		glm::vec2 scale{1.0f, 1.0f};
		GLfloat rotation = 0.0f;



		using Component::Component;

		json serialize() const override;

		std::string getTypeName() const override;

		static std::string getName();
		std::string getComponentName();

		std::string getPos(int axis);

		std::string getScale();

		std::string getRotation();

		void setPos(std::string value, int index);

		void setScale(std::string value, int index);
		
		
		UIDefinition getUI() override;

};

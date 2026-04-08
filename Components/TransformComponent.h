#pragma once
#include "Engine/Component.h"
#include <GL/gl.h>
#include <functional>
#include <glm/glm.hpp>
#include <string>

class TransformComponent : public Component {
	public:
		glm::vec2 pos{0.0f, 0.0f};
		glm::vec2 scale{1.0f, 1.0f};
		GLfloat rotation = 0.0f;

		static std::string getName() { return "Transform"; }
		std::string getComponentName() { return getName(); }
		std::string getPos() {
			return "Position: (" + std::to_string(pos.x) + ", " + std::to_string(pos.y) + ")";
		}
		std::string getScale() {
			return "Scale: (" + std::to_string(scale.x) + ", " + std::to_string(scale.y) + ")";
		}
		std::string getRotation() {
			return "Rotation: " + std::to_string(rotation);
		}
		
		
		UIDefinition getUI() {
			return {
				UIElementType::ExpansionPanel,
				"Transform",
				{
					{UIElementType::ReadOnlyField, "Pos", {}, nullptr, nullptr, std::bind(&TransformComponent::getPos, this)}
						
				}
			};
		}

};

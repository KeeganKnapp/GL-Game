#pragma once
#include "Engine/Component.h"
#include "TransformComponent.h"
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <typeindex>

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

	std::string getPos(int axis) {
			try {
				if(axis > 1 || axis < 0) {
					throw std::out_of_range("Arg must be within range of pos axes");
				}

				return std::to_string(pos[axis]);			
				
			}
			catch (const std::exception& e) {
				std::cerr << "Caught: " << e.what() << std::endl;
				return "";
			}
			
		}
		std::string getScale() {
			return "Scale: (" + std::to_string(scale.x) + ", " + std::to_string(scale.y) + ")";
		}
		std::string getRotation() {
			return "Rotation: " + std::to_string(rotation);
		}


	UIDefinition getUI() override {
		return {
			UIElementType::ExpansionPanel,
			"Camera",
			{
					{UIElementType::ExpansionPanel, "Pos", {

					{UIElementType::ReadOnlyField, "X: ", {}, nullptr, nullptr, std::bind(&CameraComponent::getPos, this, 0)},
					{UIElementType::ReadOnlyField, "Y: ", {}, nullptr, nullptr, std::bind(&CameraComponent::getPos, this, 1)}

					}
						
					}
			}
		};
	}

};

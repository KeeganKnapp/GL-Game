#include "Components/CameraComponent.h"


	void CameraComponent::update(float dt) override {
		pos = ownerTransform->pos;	
	}


	void CameraComponent::setOwner(GameObject* obj) override {
			owner = obj;
			ownerTransform = obj->transform;
	}

	std::string CameraComponent::getPos(int axis) {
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


	UIDefinition CameraComponent::getUI() override {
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


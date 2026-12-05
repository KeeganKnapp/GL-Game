#include "Components/CameraComponent.h"
#include "Engine/GameObject.h"
#include <iostream>
#include <vector>


void CameraComponent::update(float dt)  {
	if(!owner || editorCamera) return;
	pos = owner->transform.pos;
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
std::string CameraComponent::getScale() {
	return "Scale: (" + std::to_string(scale.x) + ", " + std::to_string(scale.y) + ")";
}
std::string CameraComponent::getRotation() {
	return "Rotation: " + std::to_string(rotation);
}


void CameraComponent::setPos(std::string value, int index) {
	try {
		pos[index] = std::stof(value);
	} catch (const std::invalid_argument& e) {
		std::cout << "Not a number\n";
	} catch (const std::out_of_range& e) {
		std::cout << "Too large/small\n";
	}
}




UIDefinition CameraComponent::getUI()  {
	return UIDefinition{
		.type = UIElementType::ExpansionPanel,
		.label = "Camera",
		.children = std::vector<UIDefinition>{
			{
				.type = UIElementType::ExpansionPanel, 
				.label = "Pos", 
				.children = std::vector<UIDefinition> {
					{
						.type = UIElementType::ReadWriteField,
						.label = "X: ",
						.readOnlyValueCallback = [this]() {
							return std::to_string(this->pos.x);
						},
						.writeValueCallback = [this](std::string value) {
							setPos(value, 0);	
						}
						
					},
					{
						.type = UIElementType::ReadWriteField,
						.label = "Y: ",
						.readOnlyValueCallback = [this]() {
							return std::to_string(this->pos.y);
						},
						.writeValueCallback = [this](std::string value) {
							setPos(value, 1);	
						}
					}

				}
			}
		}
	};
}


json CameraComponent::serialize() const {
	return {
		{"type", getTypeName()},
		{"pos", { pos.x , pos.x} },
		{"scale", { scale.x, scale.y } },
		{"rotation", rotation}
	};
}

std::string CameraComponent::getTypeName() const {
	return "CameraComponent";
}

#include "Components/TransformComponent.h"
#include <iostream>
#include <stdexcept>
#include <string>


std::string TransformComponent::getName() { return "Transform"; }
std::string TransformComponent:: getComponentName() { return getName(); }

std::string TransformComponent:: getPos(int axis) {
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
std::string TransformComponent:: getScale() {
	return "Scale: (" + std::to_string(scale.x) + ", " + std::to_string(scale.y) + ")";
}
std::string TransformComponent:: getRotation() {
	return "Rotation: " + std::to_string(rotation);
}


void TransformComponent::setPos(std::string value, int index) {
	try {
		pos[index] = std::stof(value);
	} catch (const std::invalid_argument& e) {
		std::cout << "Not a number\n";
	} catch (const std::out_of_range& e) {
		std::cout << "Too large/small\n";
	}
}

void TransformComponent::setScale(std::string value, int index) {
	try {
		scale[index] = std::stof(value);
	} catch (const std::invalid_argument& e) {
		std::cout << "Not a number\n";
	} catch (const std::out_of_range& e) {
		std::cout << "Too large/small\n";
	}
}




UIDefinition TransformComponent:: getUI() {
	return UIDefinition{
		.type = UIElementType::ExpansionPanel,
		.label = "Transform",
		.children = std::vector<UIDefinition>{
			{
				.type = UIElementType::ExpansionPanel, 
				.label = "Pos",
				.children = std::vector<UIDefinition>
					{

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
					},			
			},
			{
				.type = UIElementType::ExpansionPanel, 
				.label = "Scale",
				.children = std::vector<UIDefinition>
					{

						{
							.type = UIElementType::ReadWriteField,
							.label = "X: ",
							.readOnlyValueCallback = [this]() {
								return std::to_string(this->scale.x);
							},
							.writeValueCallback = [this](std::string value) {
								setScale(value, 0);	
							}

						},
						{
							.type = UIElementType::ReadWriteField,
							.label = "Y: ",
							.readOnlyValueCallback = [this]() {
								return std::to_string(this->scale.y);
							},
							.writeValueCallback = [this](std::string value) {
								setScale(value, 1);	
							}
						}
					}

			}
		}
	};
}


json TransformComponent::serialize() const {
	return {
		{"type", getTypeName()},
		{"pos", { pos.x, pos.y }},
		{"scale", { scale.x, scale.y }},
		{"rotation", rotation}
	};
		
}

std::string TransformComponent::getTypeName() const {
	return "TransformComponent";
}

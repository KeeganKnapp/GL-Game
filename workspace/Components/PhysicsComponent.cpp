#include "Components/PhysicsComponent.h"
#include <iostream>



void PhysicsComponent::setVelocity(std::string value, int index) {
	try {
		velocity[index] = std::stof(value);
	} catch (const std::invalid_argument& e) {
		std::cout << "Not a number\n";
	} catch (const std::out_of_range& e) {
		std::cout << "Too large/small\n";
	}
}

void PhysicsComponent::setAcceleration(std::string value, int index) {
	try {
		acceleration[index] = std::stof(value);
	} catch (const std::invalid_argument& e) {
		std::cout << "Not a number\n";
	} catch (const std::out_of_range& e) {
		std::cout << "Too large/small\n";
	}
}


void PhysicsComponent::setMass(std::string value) {
	try {
		mass = std::stof(value);
	} catch (const std::invalid_argument& e) {
		std::cout << "Not a number\n";
	} catch (const std::out_of_range& e) {
		std::cout << "Too large/small\n";
	}
}

void PhysicsComponent::toggleGravity() {
	useGravity = !useGravity;
}



UIDefinition PhysicsComponent::getUI() {
	return {
		.type = UIElementType::ExpansionPanel,
		.label = "Physics",
		.children = std::vector<UIDefinition>{
			{
				.type = UIElementType::ExpansionPanel,
				.label = "Velocity",
				.children = std::vector<UIDefinition>{
					{
						.type = UIElementType::ReadWriteField,
						.label = "X: ",
						.readOnlyValueCallback = [this]() {
							return std::to_string(this->velocity.x);
						},
						.writeValueCallback = [this](std::string value) {
							setVelocity(value, 0);	
						}
						
					},
					{
						.type = UIElementType::ReadWriteField,
						.label = "Y: ",
						.readOnlyValueCallback = [this]() {
							return std::to_string(this->velocity.y);
						},
						.writeValueCallback = [this](std::string value) {
							setVelocity(value, 1);	
						}
					}
				}
			},
			{
				.type = UIElementType::ExpansionPanel,
				.label = "Acceleration",
				.children = std::vector<UIDefinition>{
					{
						.type = UIElementType::ReadWriteField,
						.label = "X: ",
						.readOnlyValueCallback = [this]() {
							return std::to_string(this->acceleration.x);
						},
						.writeValueCallback = [this](std::string value) {
							setAcceleration(value, 0);	
						}

					},
					{
						.type = UIElementType::ReadWriteField,
						.label = "Y: ",
						.readOnlyValueCallback = [this]() {
							return std::to_string(this->acceleration.y);
						},
						.writeValueCallback = [this](std::string value) {
							setAcceleration(value, 1);	
						}
					}
				}
			},
			{
				.type = UIElementType::ReadWriteField,
				.label = "Mass: ",
				.readOnlyValueCallback = [this]() {
					return std::to_string(this->mass);
				},
				.writeValueCallback = [this](std::string value) {
					setMass(value);
				}

			},
			{
				.type = UIElementType::ToggleButton,
				.label = "Gravity? ",
				.onToggleCallback = [this](bool b) {
					toggleGravity();
				}
			}
		}
	};
}


json PhysicsComponent::serialize() const {
	return {
		{"type" , getTypeName()},
		{"use_gravity", this->useGravity},
		{"mass", this->mass}
	};
		
}

std::string PhysicsComponent::getTypeName() const {
	return "PhysicsComponent";
}

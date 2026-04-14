#include "Components/PhysicsComponent.h"

void PhysicsComponent::setOwner(GameObject* obj) override {
	owner = obj;
	ownerTransform = obj->transform;
}

void PhysicsComponent::applyForce(glm::vec2 force); //callback to physics engine to update positioning, no use for now

UIDefinition PhysicsComponent::getUI() override {
	return {
		UIElementType::ExpansionPanel,
		"Physics",
		{
			{UIElementType::Element, "Velocity: (" + std::to_string(velocity.x) + ", " + std::to_string(velocity.y) + ")"},
			{UIElementType::Element, "Acceleration: (" + std::to_string(acceleration.x) + ", " + std::to_string(acceleration.y) + ")"},
			{UIElementType::Element, "Mass: " + std::to_string(mass)},
			{UIElementType::Element, "Use Gravity: " + std::string(useGravity ? "Yes" : "No")},
			{UIElementType::Element, "Grounded: " + std::string(grounded ? "Yes" : "No")}
		}
	};
}



#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Engine/GameObject.h"

void PhysicsComponent::setOwner(GameObject* obj)  {
	owner = obj;
	ownerTransform = obj->transform;
}

UIDefinition PhysicsComponent::getUI()  {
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



#include "Components/ControlsComponent.h"
#include "Engine/GameObject.h"

void ControlsComponent::update(float dt) {

	if(inputActions.empty()) return;
	if(!ownerPhysics) return;

	while(!inputActions.empty()) {
		InputAction action = inputActions.front();
		inputActions.pop();

		switch(action) {

			case InputAction::Jump: {
				if(ownerPhysics->grounded)
					ownerPhysics->velocity.y = -800;	
				break;
			}

			case InputAction::WalkRight: {
				ownerPhysics->velocity.x = 200;
				break;
			}
			case InputAction::WalkLeft: {
				ownerPhysics->velocity.x = -200;
				break;
			}

			default: {
				ownerPhysics->velocity.x = 0;
			}

		}
	}

}

void ControlsComponent::setOwner(GameObject* obj) {
	owner = obj;
	ownerTransform = obj->transform;
	ownerPhysics = obj->getComponent<PhysicsComponent>();
}

void ControlsComponent::addInputAction(InputAction action) {
	inputActions.push(action);
}

UIDefinition ControlsComponent::getUI() {
	return UIDefinition{
		.type = UIElementType::ExpansionPanel,
		.label = "Controls"
	};

}

#include "Components/ControlsComponent.h"
#include "Components/PhysicsComponent.h"
#include "Input/InputManager.h"

void ControlsComponent::update(float dt, InputManager& inputManager) {
	if(inputManager.isInputActionDown(InputAction::Jump)) {
		if(ownerPhysics->grounded)
			ownerPhysics->velocity.y = -800;	
	}
	if(inputManager.isInputActionDown(InputAction::WalkRight)) {
		ownerPhysics->velocity.x = 200;
	}
	if(inputManager.isInputActionDown(InputAction::WalkLeft)) {
		ownerPhysics->velocity.x = -200;
	}
	if(!inputManager.isInputActionDown(InputAction::WalkLeft)
	 && !inputManager.isInputActionDown(InputAction::WalkRight)) {
		ownerPhysics->velocity.x = 0;
	}
}


UIDefinition ControlsComponent::getUI() {
	return UIDefinition{
		.type = UIElementType::ExpansionPanel,
		.label = "Controls"
	};

}

json ControlsComponent::serialize() const {
	return {
		{"type" , getTypeName()}
	};
		
}

std::string ControlsComponent::getTypeName() const {
	return "ControlsComponent";
}

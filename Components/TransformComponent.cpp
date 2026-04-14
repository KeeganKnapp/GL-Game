#include "Components/TransformComponent.h"


static std::string TransformComponent::getName() { return "Transform"; }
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


UIDefinition TransformComponent:: getUI() {
	return {
		UIElementType::ExpansionPanel,
		"Transform",
		{
			{UIElementType::ExpansionPanel, "Pos", {

				{UIElementType::ReadOnlyField, "X: ", {}, nullptr, nullptr, std::bind(&TransformComponent::getPos, this, 0)},
				{UIElementType::ReadOnlyField, "Y: ", {}, nullptr, nullptr, std::bind(&TransformComponent::getPos, this, 1)}

			}

			}
		}
	};
}


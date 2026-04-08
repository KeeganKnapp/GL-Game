#pragma once
#include "Engine/Component.h"
#include <GL/gl.h>
#include <glm/glm.hpp>

class PhysicsComponent : public Component {
	public:
		glm::vec2 velocity{0.0f, 0.0f};
		glm::vec2 acceleration{0.0f, 0.0f};
		glm::vec2 force{0.0f, 0.0f}; //no use for now
		bool useGravity = false;
		bool grounded = false;
		float mass = 1.0f;

		void applyForce(glm::vec2 force); //callback to physics engine to update positioning, no use for now
		
		UIDefinition getUI() override {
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
		

};

#pragma once
#include "Engine/Component.h"

#include <GL/gl.h>
#include <glm/glm.hpp>

class TransformComponent;

class PhysicsComponent : public Component {
	public:
		glm::vec2 velocity{0.0f, 0.0f};
		glm::vec2 acceleration{0.0f, 0.0f};
		glm::vec2 force{0.0f, 0.0f}; //no use for now
		bool useGravity = false;
		bool grounded = false;
		float mass = 1.0f;


	using Component::Component;


	json serialize() const override;

	std::string getTypeName() const override;


	void applyForce(glm::vec2 force); //callback to physics engine to update positioning, no use for now
	

	void setVelocity(std::string, int);

	void setAcceleration(std::string, int);

	void setMass(std::string value);

	void toggleGravity();
		
	UIDefinition getUI() override;

};

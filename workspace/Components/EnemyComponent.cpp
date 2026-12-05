#include "Components/EnemyComponent.h"
#include "Components/ControlsComponent.h"
#include "Engine/GameObject.h"
#include <limits>

void EnemyComponent::update(float dt, std::vector<ControlsComponent*> controlsComponents) {
	if (!owner) return;

	TransformComponent& myTransform = owner->transform;

	if (!ownerPhysics) return;

	float closestDist = std::numeric_limits<float>::max();
	GameObject* target = nullptr;

	// find all objects with ControlsComponent
	for (ControlsComponent* controls : controlsComponents) {
		if (!controls || !controls->owner) continue;

		GameObject* obj = controls->owner;
		glm::vec2 pos = obj->transform.pos;

		float dist = glm::distance(pos, myTransform.pos);

		if (dist < closestDist) {
			closestDist = dist;
			target = obj;
		}
	}

	if (!target) return;

	glm::vec2 dir = target->transform.pos - myTransform.pos;

	if (glm::length(dir) > 0.001f) {
		dir = glm::normalize(dir);
	}

	float speed = 150.0f;

	ownerPhysics->velocity.x = dir.x * speed;

	if (target->transform.pos.y < myTransform.pos.y - 50.0f && std::abs(target->transform.pos.x - myTransform.pos.x) < 200.0f) {
		if (ownerPhysics->grounded) {
			ownerPhysics->velocity.y = -800.0f;
		}
	}
	
	if(std::abs(target->transform.pos.x - myTransform.pos.x) < 20.0f
	&& std::abs(target->transform.pos.y - myTransform.pos.y) < 20.0f)
		target->damage(10);

}


UIDefinition EnemyComponent::getUI() {
	return UIDefinition{
		.type = UIElementType::ExpansionPanel,
		.label = "Enemy"
	};

}

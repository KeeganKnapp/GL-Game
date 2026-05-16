#include "Components/CharacterRendererComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Engine/GameObject.h"
#include <algorithm>


void CharacterRendererComponent::setRoot(Bone* rt) {
	root = rt;
}



UIDefinition CharacterRendererComponent::getUI()  {
	std::string rootName = root ? root->name : "None";

	return UIDefinition{
		.type = UIElementType::ExpansionPanel,
		.label = "CharacterRenderer",
		.children = std::vector<UIDefinition>{
			{
				.type = UIElementType::Element, 
				.label = std::string("Root Bone: ") + rootName

			}
		}
	};
}



void CharacterRendererComponent::update(float dt, Scene& scene) {
	PhysicsComponent* physics = dynamic_cast<PhysicsComponent*>(
		scene.tryGetComponent(
			owner->getComponent<PhysicsComponent>()
		)
	);
	
	if(!physics) return;

	flipped = physics->velocity.x < 0;
}

void CharacterRendererComponent::render() {
	position = owner->transform.pos;

	glEnable(GL_TEXTURE_2D);

	if (!root) {
		glDisable(GL_TEXTURE_2D);
		return;
	}

	glPushMatrix();

	// move to character position
	glTranslatef(position.x, position.y, 0.0f);

	// flip the whole skeleton around the character origin
	if (flipped) {
		glScalef(-1.0f, 1.0f, 1.0f);
	}

	// now bone transforms should be relative to local character origin
	root->transformRecursive(glm::mat4(1.0f));

	std::vector<Bone*> boneList;
	root->collectBones(boneList);

	std::sort(boneList.begin(), boneList.end(), [](Bone* a, Bone* b) {
		return a->layer < b->layer;
	});

	for (Bone* bone : boneList) {
		bone->drawBone();
	}

	glPopMatrix();

	glDisable(GL_TEXTURE_2D);
}





json CharacterRendererComponent::serialize() const {
	return {
		{"type" , getTypeName()},
		{"root" , root->serializeBone()}
	};
		
}

std::string CharacterRendererComponent::getTypeName() const {
	return "CharacterRendererComponent";
}

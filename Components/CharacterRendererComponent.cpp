#include "Components/CharacterRendererComponent.h"
#include "Components/TransformComponent.h"
#include "Engine/GameObject.h"
#include <algorithm>


void CharacterRendererComponent::setRoot(Bone* rt) {
	root = rt;
}

void CharacterRendererComponent::setOwner(GameObject* obj)  {
	owner = obj;
	ownerTransform = obj->transform;
}


UIDefinition CharacterRendererComponent::getUI()  {
	return UIDefinition{
		.type = UIElementType::ExpansionPanel,
		.label = "CharacterRenderer",
		.children = std::vector<UIDefinition>{
			{
				.type = UIElementType::Element, 
				.label = "Root Bone: " + (root ? root->name : "None")
			}
		}
	};
}


void CharacterRendererComponent::render() {

	position = owner->transform->pos;
	glm::vec2 scale = owner->transform->scale;


	glBegin(GL_QUADS);
	glVertex2f(position.x-scale.x/2,  position.y + scale.y/2);
	glVertex2f(position.x + scale.x/2,  position.y + scale.y/2);
	glVertex2f(position.x + scale.x/2, position.y -scale.y/2);
	glVertex2f(position.x -scale.x/2, position.y -scale.y/2);
	glEnd();



	glEnable(GL_TEXTURE_2D);

	if(!root) {
		return;
	}

	root->transformRecursive(glm::translate(glm::mat4(1.f), glm::vec3(position.x, position.y, 0.f)));

	std::vector<Bone*> boneList;
	root->collectBones(boneList);

	std::sort(boneList.begin(), boneList.end(), [](Bone* a, Bone* b) {
		return a->layer < b->layer;
	});

	for(Bone* bone : boneList) {
		bone->drawBone();
	}
	glDisable(GL_TEXTURE_2D);
}





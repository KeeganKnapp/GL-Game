#include "Rigging/Bone.h"
#include <GL/glut.h>
#include <GL/freeglut.h>
#include "glm/glm.hpp"
#include <glm/gtc/type_ptr.hpp>

class CharacterRendererComponent : public Component {
	public:
		Bone* root;	
		glm::vec2 position;

	CharacterRendererComponent(Bone* root) {
		this->root = root;

	}

	UIDefinition getUI() override {
		return {
			UIElementType::ExpansionPanel,
			"Character Renderer",
			{
				{UIElementType::Element, "Root Bone: " + (root ? root->name : "None")}
			}
		};
	}


	void render() {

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

};

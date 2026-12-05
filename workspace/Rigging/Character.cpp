#include <assert.h>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <glm/gtc/type_ptr.hpp>
#include "Rigging/Character.h"
#include "Rigging/Bone.h"
#include <nlohmann/json.hpp>

using namespace std;

void Character::drawCharacter() {
	//cout << "Drawing character at (" << this->x << ", " << this->y << ")" << endl;
	/*
	glPushMatrix();
	glTranslatef(this->x, this->y, 0);
	
	root->transformRecursive(glm::mat4(1.f));
	this->root->drawBone();
	glPopMatrix();
	*/

	if(!root) return;

	root -> transformRecursive(glm::translate(glm::mat4(1.f), glm::vec3(this->x, this->y, 0.f)));

	std::vector<Bone*> boneList;
	root->collectBones(boneList);

	std::sort(boneList.begin(), boneList.end(), [](Bone* a, Bone* b) {
		return a->layer < b->layer;
	});

	for(Bone* bone : boneList) {
		bone->drawBone();
	}

}
void Character::moveCharacter(float x, float y) {
		this->x = x;
		this->y = y;
}





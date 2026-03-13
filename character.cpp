#include <assert.h>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <iostream>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <vector>
#include "character.h"
#include <glm/gtc/type_ptr.hpp>

using namespace std;

void Character::drawCharacter() {
	//cout << "Drawing character at (" << this->x << ", " << this->y << ")" << endl;
	glPushMatrix();
	glTranslatef(this->x, this->y, 0);
	
	root->transformRecursive();
	this->root->drawBone();
	glPopMatrix();
}

void Character::moveCharacter(float dx, float dy) {
	this->x += dx;
	this->y += dy;
}

void Bone::drawBone() {
	glPushMatrix();
//	glTranslatef(this->pivotX, this->pivotY, 0);
//	glRotatef(this->rotation, 0.0f, 0.0f, 1.0f);
	glMultMatrixf(glm::value_ptr(finalTransformation));
	if(this->tex != -1) {
		glBindTexture(GL_TEXTURE_2D, this->tex);
		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(0, 0);
		glTexCoord2f(1.0f, 0.0f); glVertex2f(1, 0);
		glTexCoord2f(1.0f, 1.0f); glVertex2f(1, 1);
		glTexCoord2f(0.0f, 1.0f); glVertex2f(0, 1);
		glEnd();
	}
	for (Bone* child : this->children) {
		child->drawBone();
	}
	glPopMatrix();
}

void Bone::translateBone(float dx, float dy) {
	this->pivotX += dx;
	this->pivotY += dy;
	for (Bone* child : this->children) {
		child->translateBone(dx, dy);
	}
}

void Bone::rotateBone(float angle) {
	this->rotation = angle;
}

void Animation::update(float deltaTime) {
	this->currentTime += deltaTime;
}

void Animation::addKeyframe(float time, std::vector<std::pair<Bone*, float>> boneRotations) {
	this->keyframes.push_back(boneRotations);
}

void Animation::applyKeyframe() {
	if (this->keyframes.empty()) return;
	int keyframeIndex = (int)(this->currentTime) % this->keyframes.size();
	for (const auto& boneRotation : this->keyframes.at(keyframeIndex)) {
		Bone* bone = boneRotation.first;
		float angle = boneRotation.second;
		bone->rotateBone(angle);
	}

}

#include <assert.h>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <iostream>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <vector>
#include <glm/gtc/type_ptr.hpp>
#include "character.h"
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

void Bone::collectBones(vector<Bone*>& boneList) {
	boneList.push_back(this);
	for (Bone* child : this->children) {
		child->collectBones(boneList);
	}
}

void Bone::drawBone() {
	glPushMatrix();
//	glTranslatef(this->pivotX, this->pivotY, 0);
//	glRotatef(this->rotation, 0.0f, 0.0f, 1.0f);
	glMultMatrixf(glm::value_ptr(finalTransformation));
	if(this->tex != -1) {
		glBindTexture(GL_TEXTURE_2D, this->tex);
		glBegin(GL_QUADS);
		float startX = -originX * direction;
		float startY = -originY * direction;
		glTexCoord2f(0, 1); glVertex2f(startX, startY);
		glTexCoord2f(1, 1); glVertex2f(startX + w, startY);
		glTexCoord2f(1, 0); glVertex2f(startX + w, startY + h);
		glTexCoord2f(0, 0); glVertex2f(startX, startY + h);
		glEnd();
	}

	glPopMatrix();

	/*
	for (Bone* child : this->children) {
		child->drawBone();
	}
	*/
}

void Bone::transformRecursive(glm::mat4 parentTransformation) {

	finalTransformation =
		parentTransformation *
		glm::translate(glm::mat4(1.f), glm::vec3(pivotX, pivotY, 0.0f)) *
        	glm::rotate(glm::mat4(1.f), glm::radians(rotation), glm::vec3(0.f, 0.f, 1.f));
		//glm::scale(glm::mat4(1.f), glm::vec3(w, h, 1.f));

	for(auto *child : children) {
		child->transformRecursive(finalTransformation);	
	}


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


void Animation::addKeyframe(Bone* bone, float time, float rotation)
{
	if (keyframes.find(bone) == keyframes.end()) {
		keyframes[bone] = std::vector<std::pair<float, float>>();
		keyframes[bone].push_back(std::make_pair(time, rotation));
	}
	else {
		auto& frames = keyframes[bone];
		auto it = std::lower_bound(
			frames.begin(), 
			frames.end(), 
			std::make_pair(time, rotation),
			[](const std::pair<float, float>& a, const std::pair<float, float>& b) {
				return a.first < b.first;
			});
		frames.insert(it, std::make_pair(time, rotation));
	}

	auto& frames = keyframes[bone];

	float totalDuration = 0.0f;
	for (const auto& pair : keyframes[bone]) {
		if (pair.first > totalDuration) {
			totalDuration = pair.first;
		}
	}

	if (totalDuration > duration) {
		duration = totalDuration;
	}

	vector<pair<float, float>> interpolatedFrames;
	for (float i = 0.0; i <= totalDuration; i += 0.1f) {
		//fill in time gaps with linearly interpolated frames
		auto it = std::lower_bound(frames.begin(), frames.end(), std::make_pair(i, 0),
			     [](const std::pair<float, float>& a, const std::pair<float, float>& b) {
			     return a.first < b.first;
			     });
		if (it == frames.end()) {
			interpolatedFrames.push_back(frames.back());
		}
		else if (it == frames.begin()) {
			interpolatedFrames.push_back(frames.front());
		}
		else {
			auto prev = it - 1;
			float t = (i - prev->first) / (it->first - prev->first);
			float interpolatedRotation = prev->second + t * (it->second - prev->second);
			interpolatedFrames.push_back(std::make_pair(i, interpolatedRotation));
		}
	}
	keyframes[bone] = interpolatedFrames;

}

void Animation::applyKeyframe()
{
	for (auto& pair : keyframes) {
		Bone* bone = pair.first;
		vector<std::pair<float, float>>& frames = pair.second;

		auto it = std::lower_bound(frames.begin(), frames.end(), std::make_pair(currentTime, 0),
			     [](const std::pair<float, float>& a, const std::pair<float, float>& b) {
			     return a.first < b.first;
			     });
		if (it == frames.end()) {
			bone->rotation = frames.back().second;
		}
		else if (it == frames.begin()) {
			bone->rotation = frames.front().second;
		}
		else {
			auto prev = it - 1;
			float t = (currentTime - prev->first) / (it->first - prev->first);
			bone->rotation = prev->second + t * (it->second - prev->second);
		}
	}
}


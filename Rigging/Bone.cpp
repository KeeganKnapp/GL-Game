#include "Bone.h"
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


void Bone::collectBones(std::vector<Bone*>& boneList) {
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



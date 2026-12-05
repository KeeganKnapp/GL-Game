#include "Rigging/Bone.h"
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
	if(this->tex < 0) return;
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



void Bone::rotateBone(float angle) {
	this->rotation = angle;
}



Bone * Bone::deserializeBone(json j, Bone * parent) {
	Bone * root = new Bone;

	root->parent = parent;


	if(j.contains("name")) root->name = j["name"];

	if(j.contains("texture_name")) root->textureName = j["texture_name"];

	if(j.contains("rotation"))root->rotation = j["rotation"];

	if(j.contains("pivot") && j["pivot"].is_array() && j["pivot"].size() >= 2) {
		root->pivotX = j["pivot"][0];
		root->pivotY = j["pivot"][1];
	}

	if(j.contains("scale") && j["scale"].is_array() && j["scale"].size() >= 2) {
		root->w = j["scale"][0];
		root->h = j["scale"][1];
	}

	if(j.contains("origin") && j["origin"].is_array() && j["origin"].size() >= 2) {
		root->originX = j["origin"][0];
		root->originY = j["origin"][1];
	}


	if(j.contains("children")) {
		for(const auto childJson : j["children"]) {
			root->children.push_back(deserializeBone(childJson, root));
		}
	}

	return root;
}


json Bone::serializeBone() const {
	json j;

	j["name"] = name;
	j["texture_name"] = textureName;
	j["pivot"] = {pivotX, pivotY};
	j["scale"] = {w, h};
	j["origin"] = {originX, originY};
	j["rotation"] = rotation;
	j["children"] = json::array();

	for(Bone * child : children) {
		j["children"].push_back(child->serializeBone());
	}

	return j;
}



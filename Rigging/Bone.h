#include <GL/gl.h>
#include <glm/ext/matrix_float4x4.hpp>
#include <string>
#include <vector>
#pragma once

class Bone {
public:
	std::string name;
	GLuint tex = -1;
	int layer = 0;
	float w, h;
	float pivotX, pivotY; //where the bones joint is relative to the parent
	float originX, originY; //where the bones joint is inside itself, relative to the texture
	glm::mat4 finalTransformation;
	float rotation;
	Bone * parent;
	std::vector<Bone*> children;
	float direction = 1;

	void drawBone();
	void collectBones(std::vector<Bone*>& boneList);
	void translateBone(float dx, float dy);
	void transformRecursive(glm::mat4 parentTransformation);
	void rotateBone(float angle);
	
};


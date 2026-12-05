#include <GL/gl.h>
#include <glm/ext/matrix_float4x4.hpp>
#include <string>
#include <vector>
#include "nlohmann/json.hpp"

#pragma once


using json = nlohmann::json_abi_v3_12_0::json;

class Bone {
public:

	std::string name;
	std::string textureName = "";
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
	static Bone * deserializeBone(json j, Bone * parent);
	json serializeBone() const;

	void collectBones(std::vector<Bone*>& boneList);
	void transformRecursive(glm::mat4 parentTransformation);
	void rotateBone(float angle);
	
};


#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

using namespace std;

class Bone {
public:
	string name;
	GLuint tex = -1;
	float w, h;
	float pivotX, pivotY;
	glm::vec3 position;
	glm::mat4 finalTransformation;
	float rotation;
	std::vector<Bone*> children;

	void drawBone();
	void translateBone(float dx, float dy);
	void transformRecursive() {
		finalTransformation =
		glm::translate(glm::mat4(1.f), position) *
		glm::rotate(glm::mat4(1.f), rotation, glm::vec3(0.f, 0.f, 1.f)) *
		glm::scale(glm::mat4(1.f), glm::vec3(w,h,0.f));
		//t r s p
		

	}
	void rotateBone(float angle);
};

class Character {
public:
	Bone* root;
	int x, y;
	
	void drawCharacter();
	void moveCharacter(float dx, float dy);
};

class Animation {
public:
	float currentTime;
	
	void update(float deltaTime);

	void addKeyframe(float time, std::vector<std::pair<Bone*, float>> boneRotations);
	void applyKeyframe();
private:
	//vector of keyframes with vector of bone rotations, 
	std::vector<std::vector<std::pair<Bone*, float>>> keyframes;

};





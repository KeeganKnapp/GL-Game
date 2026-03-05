#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <vector>
#include <string>

using namespace std;

class Bone {
public:
	string name;
	GLuint tex = -1;
	float w, h;
	float pivotX, pivotY;
	float rotation;
	std::vector<Bone*> children;

	void drawBone();
	void translateBone(float dx, float dy);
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





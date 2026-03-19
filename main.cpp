#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <FreeImage.h>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "character.h"
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>

using namespace std;

#define WIN_X 100
#define WIN_Y 100
#define WIN_H 600
#define WIN_W 900

using json = nlohmann::json;


int frame = 0;
bool displayAxes = false;
bool showScene = true;

Character* character;

Bone* tempHead;

bool audioPaused = false;
int track = 0;

Animation* animation;

GLuint texID[8];

char * textureFileNames[8] = {
	(char*)"Sprites/Head.PNG",
	(char*)"Sprites/Torso.PNG",
	(char*)"Sprites/Arm.PNG",
	(char*)"Sprites/Forearm.PNG",
	(char*)"Sprites/Thigh.PNG",
	(char*)"Sprites/Shin.PNG",
	(char*)"Sprites/Shoe.PNG",
	(char*)"Sprites/Neck.PNG"
};

void display() {
	glEnable(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, texID[frame]);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0,WIN_W,WIN_H,0,-1,1);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if(character)
		character->drawCharacter();

	//if(tempHead)
	//	tempHead->rotation += 1.0f;

	if(animation) {
		animation->update(0.1f);
		animation->applyKeyframe();
	}
	glDisable(GL_TEXTURE_2D);

	//animation->update(0.1f);
	//animation->applyKeyframe();

	/*
	if (displayAxes) {
	//y
	glColor3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_LINES);
		glVertex2f(WIN_W/2, WIN_H/2);
		glVertex2f(WIN_W/2, WIN_H/2 - 100);
	glEnd();

	//y arrow
	glBegin(GL_TRIANGLES);
		glVertex2f(WIN_W/2 - 5, WIN_H/2-100);
		glVertex2f(WIN_W/2, WIN_H/2-110);
		glVertex2f(WIN_W/2 + 5, WIN_H/2-100);
	glEnd();

	glColor3f(1.0f, 0.0f, 0.0f);
	//x 
	glBegin(GL_LINES);
		glVertex2f(WIN_W/2, WIN_H/2);
		glVertex2f(WIN_W/2 + 100, WIN_H/2);
	glEnd();

	//x arrow
	glBegin(GL_TRIANGLES);
		glVertex2f(WIN_W/2 + 100, WIN_H/2-5);
		glVertex2f(WIN_W/2 + 105, WIN_H/2);
		glVertex2f(WIN_W/2 + 100, WIN_H/2+5);
	glEnd();
	}
	*/
	

	glutSwapBuffers();
}

void nextTrack() {
	Mix_HaltMusic();
	track = (track + 1) % 3;	

	switch (track) {
		case 0:
			Mix_PlayMusic(Mix_LoadMUS("Sound/1.mp3"), -1);
			break;
		case 1:
			Mix_PlayMusic(Mix_LoadMUS("Sound/2.mp3"), -1);
			break;
		case 2:
			Mix_PlayMusic(Mix_LoadMUS("Sound/3.mp3"), -1);
			break;
	}
}

void init(void) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glClearColor(1.0, 1.0, 1.0, 1.0); // clear the window screen
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

	if(SDL_Init(SDL_INIT_AUDIO) < 0) {
		printf("Failed to initialize SDL: %s\n", SDL_GetError());
		return;
	}

	if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
		printf("Failed to initialize SDL_mixer: %s\n", Mix_GetError());
		SDL_Quit();
		return;
	}



	Mix_Music* music = NULL;
	int song = rand() % 3 + 1; 
	switch (song) {
		case 1:
			music = Mix_LoadMUS("Sound/1.mp3");
			break;
		case 2:
			music = Mix_LoadMUS("Sound/2.mp3");
			break;
		case 3:
			music = Mix_LoadMUS("Sound/3.mp3");
			break;
	}

	if (!music) {
		printf("Failed to load music: %s\n", Mix_GetError());
		Mix_CloseAudio();
		SDL_Quit();
		return;
	}
	
	nextTrack();
}

void createAnimationFromJson(Animation* animation, std::string animName, Character* character) {
	std::ifstream file("Animations/" + animName + ".json");
	if(!file.is_open()) {
		std::cerr << "Failed to open animation\n";
		return;
	}

	json j;
	file >> j;

	std::string name = j["name"];
	
	std::vector<Bone*> boneList;
	character->root->collectBones(boneList);

	cout << "collected bones: ";
	for(Bone* b : boneList) 
		cout << b->name << endl;

	for(auto& [boneName, keyframes] : j["tracks"].items()) {
		Bone* found = nullptr;
		for(Bone* bone : boneList) {
			if(bone->name == boneName) {
				found = bone;
				break;
    			} 
		}

		if(!found) {
			cout << "Bone " << boneName << " not found" << endl;
			continue;
		}

		for (auto& kf : keyframes) {
			float time = kf["time"];
			float rotation = kf["rotation"];
			cout << "Adding keyframe to" << boneName << "at time " << time << endl;
			animation->addKeyframe(found, time, rotation);
		}
		
	}

}

void initCharacter() {
	character = new Character();
	character->x = WIN_W/2;
	character->y = WIN_H/2;
/*
	Bone* root = new Bone();
	root->name = "root";
	root->w = 25;
	root->h = 100;
	root->pivotX = -25;
	root->pivotY = 0;
	root->tex = texID[1];

	character->root = root;
*/

	Bone* root = new Bone();
	root->name = "root";
	root->w = 100;
	root->h = 100;
	root->originX = 0;
	root->originY = 0;
	root->pivotX = 0;
	root->pivotY = 0;


	Bone* torso = new Bone();
	torso->layer = 5;
	torso->name = "torso";
	torso->w = 100;
	torso->h = 100;
	torso->originX = 50;
	torso->originY = 0;
	torso->pivotX = 0;
	torso->pivotY = 0;
	torso->parent = root;
	torso->tex = texID[1];


	Bone* head = new Bone();
	head->name = "head";
	head->layer = 5;
	head->w = 100;
	head->h = 100;
	head->originX = 50;
	head->originY = 100;
	head->pivotX = 5;
	head->pivotY = 8;
	head->tex = texID[0];

	Bone* neck = new Bone();
	neck->layer = 4;
	neck->name = "neck";
	neck->w = 100;
	neck->h = 100;
	neck->originX = 50;
	neck->originY = 70;
	neck->pivotX = 0;
	neck->pivotY = 25;
	neck->parent = torso;
	neck->tex = texID[7];




	Bone* leftArm = new Bone();
	leftArm->name = "leftArm";
	leftArm->layer = 2;
	leftArm->w = 100;
	leftArm->h = 100;
	leftArm->pivotX = 0;
	leftArm->pivotY = 20;
	leftArm->originX = 50;
	leftArm->originY = 30;
	leftArm->tex = texID[2];

	Bone* leftForearm = new Bone();
	leftForearm->name = "leftForearm";
	leftForearm->layer = 3;
	leftForearm->w = 100;
	leftForearm->h = 100;
	leftForearm->pivotX = -3;
	leftForearm->pivotY = 15;
	leftForearm->originX = 40;
	leftForearm->originY = 10;
	leftForearm->tex = texID[3];

	Bone* rightForearm = new Bone();
	rightForearm->name = "rightForearm";
	rightForearm->layer = 6;
	rightForearm->w = 100;
	rightForearm->h = 100;
	rightForearm->pivotX = -3;
	rightForearm->pivotY = 15;
	rightForearm->originX = 40;
	rightForearm->originY = 10;
	rightForearm->tex = texID[3];


	Bone* rightArm = new Bone();
	rightArm->name = "rightArm";
	rightArm->layer = 7;
	rightArm->w = 100;
	rightArm->h = 100;
	rightArm->pivotX = 0;
	rightArm->pivotY = 20;
	rightArm->originX = 50;
	rightArm->originY = 30;
	rightArm->tex = texID[2];

	Bone* leftLeg = new Bone();
	leftLeg->name = "leftLeg";
	leftLeg->layer = 4;
	leftLeg->w = 100;
	leftLeg->h = 100;
	leftLeg->pivotX = 0;
	leftLeg->pivotY = 100;
	leftLeg->originX = 50;
	leftLeg->originY = 30;
	leftLeg->tex = texID[4];

	Bone* rightLeg = new Bone();
	rightLeg->name = "rightLeg";
	rightLeg->layer = 5;
	rightLeg->w = 100;
	rightLeg->h = 100;
	rightLeg->pivotX = 0;
	rightLeg->pivotY = 100;
	rightLeg->originX = 50;
	rightLeg->originY = 30;
	rightLeg->tex = texID[4];

	Bone * rightShin = new Bone();
	rightShin->name = "rightShin";
	rightShin->layer = 4;
	rightShin->w = 100;
	rightShin->h = 100;
	rightShin->pivotX = 0;
	rightShin->pivotY = 45;
	rightShin->originX = 45;
	rightShin->originY = 20;
	rightShin->tex = texID[5];

	Bone * leftShin = new Bone();
	leftShin->name = "leftShin";
	leftShin->layer = 4;
	leftShin->w = 100;
	leftShin->h = 100;
	leftShin->pivotX = 0;
	leftShin->pivotY = 45;
	leftShin->originX = 45;
	leftShin->originY = 20;
	leftShin->tex = texID[5];

	Bone * rightFoot = new Bone();
	rightFoot->name = "rightFoot";
	rightFoot->layer = 6;
	rightFoot->w = 100;
	rightFoot->h = 100;
	rightFoot->pivotX = 0;
	rightFoot->pivotY = 50;
	rightFoot->originX = 30;
	rightFoot->originY = 30;
	rightFoot->tex = texID[6];

	Bone * leftFoot = new Bone();
	leftFoot->name = "leftFoot";
	leftFoot->layer = 5;
	leftFoot->w = 100;
	leftFoot->h = 100;
	leftFoot->pivotX = 0;
	leftFoot->pivotY = 50;
	leftFoot->originX = 30;
	leftFoot->originY = 30;
	leftFoot->tex = texID[6];

	torso->children.push_back(leftArm);
	torso->children.push_back(rightArm);
	torso->children.push_back(leftLeg);
	torso->children.push_back(rightLeg);
	root->children.push_back(torso);
	//rightArm->children.push_back(rightForearm);
	character->root = root;
	rightLeg->children.push_back(rightShin);
	leftLeg->children.push_back(leftShin);
	rightShin->children.push_back(rightFoot);
	leftShin->children.push_back(leftFoot);
	leftArm->children.push_back(leftForearm);
	rightArm->children.push_back(rightForearm);

	torso->children.push_back(neck);
	neck->children.push_back(head);


	animation = new Animation();
	createAnimationFromJson(animation, "Walk", character);

/*	
	animation = new Animation();
	animation->addKeyframe(leftArm, 0.0f, 0.0f);
	animation->addKeyframe(leftArm, 2.0f, 60.0f);
	animation->addKeyframe(leftArm, 4.0f, 0.0f);
	animation->addKeyframe(leftArm, 6.0f, -60.0f);
	animation->addKeyframe(leftArm, 8.0f, 0.0f);

	animation->addKeyframe(rightArm, 0.0f, 0.0f);
	animation->addKeyframe(rightArm, 2.0f, -60.0f);
	animation->addKeyframe(rightArm, 4.0f, 0.0f);
	animation->addKeyframe(rightArm, 6.0f, 60.0f);
	animation->addKeyframe(rightArm, 8.0f, 0.0f);

	animation->addKeyframe(leftLeg, 0.0f, 0.0f);
	animation->addKeyframe(leftLeg, 2.0f, -30.0f);
	animation->addKeyframe(leftLeg, 4.0f, 0.0f);
	animation->addKeyframe(leftLeg, 6.0f, 30.0f);
	animation->addKeyframe(leftLeg, 8.0f, 0.0f);

	animation->addKeyframe(rightLeg, 0.0f, 0.0f);
	animation->addKeyframe(rightLeg, 2.0f, 30.0f);
	animation->addKeyframe(rightLeg, 4.0f, 0.0f);
	animation->addKeyframe(rightLeg, 6.0f, -30.0f);
	animation->addKeyframe(rightLeg, 8.0f, 0.0f);

	animation->addKeyframe(rightShin, 0.0f, 0.0f);
	animation->addKeyframe(rightShin, 2.0f, 0.0f);
	animation->addKeyframe(rightShin, 4.0f, 60.0f);
	animation->addKeyframe(rightShin, 6.0f, 0.0f);
	animation->addKeyframe(rightShin, 8.0f, 0.0f);
	
	animation->addKeyframe(leftShin, 0.0f, 60.0f);
	animation->addKeyframe(leftShin, 2.0f, 0.0f);
	animation->addKeyframe(leftShin, 4.0f, 0.0f);
	animation->addKeyframe(leftShin, 6.0f, 0.0f);
	animation->addKeyframe(leftShin, 8.0f, 60.0f);

	animation->addKeyframe(rightFoot, 0.0f, 20.0f);
	animation->addKeyframe(rightFoot, 2.0f, 0.0f);
	animation->addKeyframe(rightFoot, 4.0f, 40.0f);
	animation->addKeyframe(rightFoot, 6.0f, 0.0f);
	animation->addKeyframe(rightFoot, 8.0f, 20.0f);

	animation->addKeyframe(leftFoot, 0.0f, 40.0f);
	animation->addKeyframe(leftFoot, 2.0f, 0.0f);
	animation->addKeyframe(leftFoot, 4.0f, 20.0f);
	animation->addKeyframe(leftFoot, 6.0f, 0.0f);
	animation->addKeyframe(leftFoot, 8.0f, 40.0f);

*/
}





void clear(void) {
	glClear(GL_COLOR_BUFFER_BIT);
	glutSwapBuffers();
}

void loadTextures() {
    glGenTextures(8, texID);

    for (int i = 0; i < 8; i++) {
        printf("Trying to load: %s\n", textureFileNames[i]);

        FREE_IMAGE_FORMAT format = FreeImage_GetFileType(textureFileNames[i], 0);
        if (format == FIF_UNKNOWN) {
            format = FreeImage_GetFIFFromFilename(textureFileNames[i]);
        }

        if (format == FIF_UNKNOWN) {
            printf("Unknown file type for texture image file %s\n", textureFileNames[i]);
            continue;
        }

        FIBITMAP* bitmap = FreeImage_Load(format, textureFileNames[i], 0);
        if (!bitmap) {
            printf("Failed to load image %s\n", textureFileNames[i]);
            continue;
        }

        FIBITMAP* bitmap2 = FreeImage_ConvertTo32Bits(bitmap);
        FreeImage_Unload(bitmap);

        if (!bitmap2) {
            printf("Failed to convert image to 32 bits: %s\n", textureFileNames[i]);
            continue;
        }

        void* imgData = FreeImage_GetBits(bitmap2);
        int imgWidth = FreeImage_GetWidth(bitmap2);
        int imgHeight = FreeImage_GetHeight(bitmap2);

        if (!imgData) {
            printf("Failed to get texture data from %s\n", textureFileNames[i]);
            FreeImage_Unload(bitmap2);
            continue;
        }

        printf("Loaded %s, size %dx%d\n", textureFileNames[i], imgWidth, imgHeight);

        glBindTexture(GL_TEXTURE_2D, texID[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imgWidth, imgHeight, 0,
                     GL_BGRA_EXT, GL_UNSIGNED_BYTE, imgData);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

        FreeImage_Unload(bitmap2);
    }
}

void timer(int v)
{
	frame++;

	if (frame >= 6) {
		frame = 0;
	}

	glutPostRedisplay();
	glutTimerFunc(50, timer, v); 
}

void onSpecialKeyPress(int key, int x, int y) {
	switch (key) {
		case GLUT_KEY_LEFT:
			character->moveCharacter(-10, 0);
			break;
		case GLUT_KEY_RIGHT:
			character->moveCharacter(10, 0);
			break;
		case GLUT_KEY_UP:
			character->moveCharacter(0, -10);
			break;
		case GLUT_KEY_DOWN:
			character->moveCharacter(0, 10);
			break;
	}
	glutPostRedisplay();
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);                          
	glutInitDisplayMode(GLUT_RGB);    
	glutInitWindowSize(WIN_W, WIN_H);                    
	glutInitWindowPosition(WIN_X, WIN_Y);                
	glutCreateWindow("811220952 Keegan Knapp");                

	glutTimerFunc(0, timer, 0);                         
	
	init();
	FreeImage_Initialise();
	loadTextures();

	initCharacter();

	glutSpecialFunc(onSpecialKeyPress);

	glutDisplayFunc(display);                        
	glutMainLoop();                                  
}

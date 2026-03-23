#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <FreeImage.h>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "gameobject.h"
#include "character.h"
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>

using namespace std;
using json = nlohmann::json;

#define WIN_X 800
#define WIN_Y 800
#define WIN_H 2000
#define WIN_W 3000

float cameraX = 0;
float cameraY = 0;

bool paused = false;
float gameTimer = 20;
int collectiblesCt = 0;

bool titleScreen = true;
bool gameOver = false;
bool win = false;

Mix_Chunk* jumpSFX;
Mix_Chunk* winSFX;
Mix_Chunk* gameOverSFX;



int frame = 0;
bool displayAxes = false;
bool showScene = true;

Character* character;
Animation* stand;
Animation* walk;
GameObject* mainCharacter;



std::vector<GameObject*> worldObjects;

int track = 0;

//float deltaTime;
//float lastTime;

float accumulator = 0.0f;
float dt = 0.01667f;

GLuint texID[8];

char * textureFileNames[11] = {
	(char*)"Sprites/Head.PNG",
	(char*)"Sprites/Torso.PNG",
	(char*)"Sprites/Arm.PNG",
	(char*)"Sprites/Forearm.PNG",
	(char*)"Sprites/Thigh.PNG",
	(char*)"Sprites/Shin.PNG",
	(char*)"Sprites/Shoe.PNG",
	(char*)"Sprites/Neck.PNG",
	(char*)"Sprites/Brick.png",
	(char*)"Sprites/Banana.png",
	(char*)"Sprites/Finish.png"
};

void drawText(float x, float y, const char* text)
{
	glDisable(GL_TEXTURE_2D);
	glColor3f(0.0f, 0.0f, 0.0f);
	glPushMatrix();
	glTranslatef(x, y, 0);

	glScalef(1.0f, -1.0f, 0.0f); // <-- controls size

	for (const char* c = text; *c != '\0'; c++) {
		glutStrokeCharacter(GLUT_STROKE_ROMAN, *c);
	}

	glPopMatrix();

	glEnable(GL_TEXTURE_2D);
}

void drawAxes() {
	glDisable(GL_TEXTURE_2D);
	//y
	glColor3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_LINES);
		glVertex2f(mainCharacter->x, mainCharacter->y-400);
		glVertex2f(mainCharacter->x, mainCharacter->y);
	glEnd();

	//y arrow
	glBegin(GL_TRIANGLES);
		glVertex2f(mainCharacter->x-10, mainCharacter->y-400);
		glVertex2f(mainCharacter->x, mainCharacter->y-415);
		glVertex2f(mainCharacter->x+10, mainCharacter->y-400);
	glEnd();

	glColor3f(1.0f, 0.0f, 0.0f);
	glBegin(GL_LINES);
		glVertex2f(mainCharacter->x, mainCharacter->y);
		glVertex2f(mainCharacter->x+400, mainCharacter->y);
	glEnd();

	//y arrow
	glBegin(GL_TRIANGLES);
		glVertex2f(mainCharacter->x+400, mainCharacter->y-10);
		glVertex2f(mainCharacter->x+415, mainCharacter->y);
		glVertex2f(mainCharacter->x+400, mainCharacter->y+10);
	glEnd();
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
	
	glDisable(GL_TEXTURE_2D);
}

void display() {
	glBindTexture(GL_TEXTURE_2D, texID[frame]);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(
		cameraX - WIN_W/2,	cameraX + WIN_W/2,      //left, right
	 	cameraY + WIN_H/2,	cameraY - WIN_H/2,	//bottom, top
		-1,	1	    				//near, far
	);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if(titleScreen) {

		drawText(cameraX- WIN_W/4, cameraY, "Random mario game,");
		drawText(cameraX- WIN_W/4, cameraY+200, "but with my character rig");
		drawText(cameraX- WIN_W/4, cameraY+400, "Press enter to start");

	}
	else if(gameOver) {
		drawText(cameraX- WIN_W/4, cameraY, "Game Over");
	}
	else if(win) {
		drawText(cameraX- WIN_W/4, cameraY, "Win");
	}
	else {
		
		

		//float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
		//deltaTime = currentTime - lastTime;
		//lastTime = currentTime;

		//if(tempHead)
		//	tempHead->rotation += 1.0f;
		//
		drawText(cameraX - WIN_W/2 + 100, cameraY - WIN_H/2 + 100, std::to_string(gameTimer).c_str());

		drawText(cameraX + WIN_W/2 - 200, cameraY - WIN_H/2 + 100, std::to_string(mainCharacter->collectiblesCount).c_str());

		if(walk && mainCharacter->vx != 0) {
			walk->update(0.1f);
			walk->applyKeyframe();
		}
		else if(stand && mainCharacter->vx == 0) {
			stand->update(0.1f);
			stand->applyKeyframe();
		}

		drawAxes();	

		for(auto* gameObject : worldObjects) {
			gameObject->drawGameObject(gameObject);
			gameObject->drawHitBox();
		}

		cameraX = mainCharacter->x;
		cameraY = mainCharacter->y;
		//animation->update(0.1f);
		//animation->applyKeyframe();


		if(paused) {
			drawText(cameraX- WIN_W/4, cameraY+400, "Paused");
		}
	}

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

void initGameObjects() {
	mainCharacter = new GameObject();
	mainCharacter-> sizeX = 120;
	mainCharacter-> sizeY = 300;
	mainCharacter->gravity = true;
	mainCharacter->character = character;
	mainCharacter->x = -300;
	//character->y = (mainCharacter->y) - mainCharacter->sizeY/4;
	//character->y -= 80;
	worldObjects.push_back(mainCharacter);

	GameObject* floor = new GameObject();
	floor->colorR = 0;
	floor->colorG = 0;
	floor->colorB = 0;
	floor->y = 500;
	floor->sizeX = 10000;
	floor->sizeY = 100;
	floor->isSolid = true;
	floor->texID = 9;
	worldObjects.push_back(floor);



	GameObject* platform0 = new GameObject();
	platform0->colorR = 0;
	platform0->colorG = 0;
	platform0->colorB = 0;
	platform0->y = 300;
	platform0->x = 100;
	platform0->sizeX = 300;
	platform0->sizeY = 100;
	platform0->isSolid = true;
	platform0->texID = 9;
	worldObjects.push_back(platform0);

	GameObject* platform1 = new GameObject();
	platform1->y = 100;
	platform1->x = 600;
	platform1->sizeX = 300;
	platform1->sizeY = 100;
	platform1->isSolid = true;
	platform1->texID = 9;
	worldObjects.push_back(platform1);

	GameObject* platform2 = new GameObject();
	platform2->y = -100;
	platform2->x = 1100;
	platform2->sizeX = 300;
	platform2->sizeY = 100;
	platform2->isSolid = true;
	platform2->texID = 9;
	worldObjects.push_back(platform2);

	GameObject* platform3 = new GameObject();
	platform3->y = -100;
	platform3->x = 2000;
	platform3->sizeX = 1000;
	platform3->sizeY = 100;
	platform3->isSolid = true;
	platform3->texID = 9;
	worldObjects.push_back(platform3);

	GameObject* wall = new GameObject();
	wall->y = 200;
	wall->x = 2600;
	wall->sizeX = 100;
	wall->sizeY = 1000;
	wall->isSolid = true;
	wall->texID = 9;
	worldObjects.push_back(wall);


	Character* banana = new Character();
	Bone* bananaBone = new Bone();
	bananaBone->tex = 10;
	bananaBone->w = 100;
	bananaBone->h = 100;
	bananaBone->originX = 50;
	bananaBone->originY = 50;
	banana->root = bananaBone;

	Character* banana2 = new Character();
	Bone* bananaBone2 = new Bone();
	bananaBone2->tex = 10;
	bananaBone2->w = 100;
	bananaBone2->h = 100;
	bananaBone2->originX = 50;
	bananaBone2->originY = 50;
	banana2->root = bananaBone2;


	GameObject* collectible = new GameObject();
	collectible->y = -200;
	collectible->x = 2100;
	collectible->sizeX = 100;
	collectible->sizeY = 100;
	collectible->isSolid = false;
	collectible->character = banana;
	collectible->isCollectible = true;
	worldObjects.push_back(collectible);

	GameObject* collectible2 = new GameObject();
	collectible2->y = 0;
	collectible2->x = 100;
	collectible2->sizeX = 100;
	collectible2->sizeY = 100;
	collectible2->isSolid = false;
	collectible2->character = banana2;
	collectible2->isCollectible = true;
	worldObjects.push_back(collectible2);



	Character* flag = new Character();
	Bone* flagBone = new Bone();
	flagBone->tex = 11;
	flagBone->w = 200;
	flagBone->h = 200;
	flagBone->originX = 100;
	flagBone->originY = 100;
	flag->root = flagBone;

	GameObject* finishFlag = new GameObject();
	finishFlag->y = 350;
	finishFlag->x = 3000;
	finishFlag->sizeX = 200;
	finishFlag->sizeY = 200;
	finishFlag->isSolid = false;
	finishFlag->character = flag;
	finishFlag->isCollectible = true;
	finishFlag->isFinish = true;
	worldObjects.push_back(finishFlag);





}

void initCharacter() {
	character = new Character();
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
	root->originX = 50;
	root->originY = 50;
	root->pivotX = 0;
	root->pivotY = 50;


	Bone* torso = new Bone();
	torso->layer = 5;
	torso->name = "torso";
	torso->w = 100;
	torso->h = 100;
	torso->originX = 50;
	torso->originY = 0;
	torso->pivotX = 0;
	torso->pivotY = -125;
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
	leftForearm->layer = 1;
	leftForearm->w = 100;
	leftForearm->h = 100;
	leftForearm->pivotX = -7;
	leftForearm->pivotY = 35;
	leftForearm->originX = 40;
	leftForearm->originY = 25;
	leftForearm->tex = texID[3];

	Bone* rightForearm = new Bone();
	rightForearm->name = "rightForearm";
	rightForearm->layer = 6;
	rightForearm->w = 100;
	rightForearm->h = 100;
	rightForearm->pivotX = -7;
	rightForearm->pivotY = 35;
	rightForearm->originX = 40;
	rightForearm->originY = 25;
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
	rightFoot->pivotX = -5;
	rightFoot->pivotY = 60;
	rightFoot->originX = 30;
	rightFoot->originY = 40;
	rightFoot->tex = texID[6];

	Bone * leftFoot = new Bone();
	leftFoot->name = "leftFoot";
	leftFoot->layer = 5;
	leftFoot->w = 100;
	leftFoot->h = 100;
	leftFoot->pivotX = -5;
	leftFoot->pivotY = 60;
	leftFoot->originX = 30;
	leftFoot->originY = 40;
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


	walk = new Animation();
	createAnimationFromJson(walk, "Run", character);

	stand = new Animation();
	createAnimationFromJson(stand, "Stand", character);



/*	
	animation = new Animation();
	animation->addKeyframe(leftArm, 0.0f, 0.0f);
	animation->addKeyframe(leftArm, 2.0f, 60.0f);
	animation->addKeyframe(leftArm, 4.0f, 0.0f);
	animation->addKeyframe(leftArm, 6.0f, -60.0f);
	animation->addKeyframe(leftArm, 8.0f, 0.0f);
*/
}


void clear(void) {
	glClear(GL_COLOR_BUFFER_BIT);
	glutSwapBuffers();
}

void loadTextures() {
	int texLength = 11;
	glGenTextures(texLength, texID);

	for (int i = 0; i < texLength; i++) {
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




void sim() {
	if(!paused && !titleScreen && !gameOver) {

		for(auto* gobj : worldObjects) {
			if(gobj->gravity) {
				gobj->applyForce(0.0f, 980.0f * gobj->mass);
			}
			gobj->updateGameObject(dt, worldObjects);
		}

		if(mainCharacter->win && !win && !win) {
			Mix_PlayChannel(-1, winSFX, 0);
			win = true;
		}

		gameTimer -= dt;

		if(gameTimer <= 0 && !gameOver && !win) {

			Mix_PlayChannel(-1, gameOverSFX, 0);

			gameOver = true;
		}

	}


}


void onSpecialKeyPress(int key, int x, int y) {
	switch (key) {
		case GLUT_KEY_LEFT:
			mainCharacter->vx = -300;
			break;
		case GLUT_KEY_RIGHT:
			mainCharacter->vx = 300;
			break;
		case GLUT_KEY_UP:
			if(mainCharacter->grounded) {
				Mix_PlayChannel(-1, jumpSFX, 0);
				mainCharacter->vy = -700;
			}
			break;
		case GLUT_KEY_DOWN:
			//mainCharacter->vy = 100;
			break;
	}
	glutPostRedisplay();
}

void onSpecialUp(int key, int x, int y) {
	switch (key) {
		case GLUT_KEY_LEFT:
			mainCharacter->vx = 0;
			break;
		case GLUT_KEY_RIGHT:
			mainCharacter->vx = 0;
			break;
		case GLUT_KEY_UP:
			//mainCharacter->vy = 0;
			break;
		case GLUT_KEY_DOWN:
			//mainCharacter->vy = 0;
			break;
	}

}

void onKeyUp(unsigned char key, int x, int y) {
	switch(key) {
		case 'a':
			mainCharacter->vx = 0;
			break;
		case 'd':
			mainCharacter->vx = 0;
			break;
	}
}

void onKeyDown(unsigned char key, int x, int y) {
	switch(key) {
		case 32:
			if(mainCharacter->grounded) {
				mainCharacter->vy = -700;
				Mix_PlayChannel(-1, jumpSFX, 0);
			}
			break;
		case 'a':
			mainCharacter->vx = -300;
			break;
		case 'd':
			mainCharacter->vx = 300;
			break;
		case 27: //esc
			if(paused) {
				Mix_ResumeMusic();
			}
			else
				Mix_PauseMusic();
			paused = !paused;

		case 13: //enter
			titleScreen = false;
			gameOver = false;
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

	// Initialize SDL_mixer
	if (Mix_Init(MIX_INIT_MP3) < 0) {
		std::cout << "Could not initialize mixer" << std::endl;
	}

	if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
		printf("Failed to initialize SDL_mixer: %s\n", Mix_GetError());
		SDL_Quit();
		return;
	}


	//load textures
	FreeImage_Initialise();
	loadTextures();

	//load character bones with textures
	initCharacter();

	worldObjects = std::vector<GameObject*>();

	initGameObjects();
	

	jumpSFX = Mix_LoadWAV("Sound/Jump.wav");
	winSFX = Mix_LoadWAV("Sound/Win.wav");
	gameOverSFX = Mix_LoadWAV("Sound/GameOver.wav");

	//music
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

void timer(int v)
{
	float frameTime = 0.01667f;
	accumulator += frameTime;

	while (accumulator >= dt) {
		sim();
		accumulator -= dt;
	}

	glutPostRedisplay();
	glutTimerFunc(10, timer, v); 
}


int main(int argc, char** argv) {
	glutInit(&argc, argv);                          
	glutInitDisplayMode(GLUT_RGB);    
	glutInitWindowSize(WIN_W, WIN_H);                    
	glutInitWindowPosition(WIN_X, WIN_Y);                
	glutCreateWindow("811220952 Keegan Knapp");                

	glutTimerFunc(0, timer, 0);                         
	
	init();
	glutSpecialFunc(onSpecialKeyPress);
	glutSpecialUpFunc(onSpecialUp);
	glutKeyboardFunc(onKeyDown);
	glutKeyboardUpFunc(onKeyUp);

	glutDisplayFunc(display);                        
	glutMainLoop();                                  
}

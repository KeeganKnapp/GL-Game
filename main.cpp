#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "character.h"
#include <string>

#define WIN_X 100
#define WIN_Y 100
#define WIN_H 600
#define WIN_W 900


int frame = 0;
bool displayAxes = false;
bool showScene = true;

Character* character;
Animation* animation;

bool audioPaused = false;
int track = 0;

GLuint texID[4];

char * textureFileNames[6] = {
	(char*)"Sprites/Head.png",
	(char*)"Sprites/Torso.png",
	(char*)"Sprites/LeftArm.png",
	(char*)"Sprites/RightArm.png",
	(char*)"Sprites/LeftLeg.png",
	(char*)"Sprites/RightLeg.png"
};

void display() {
	glEnable(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, texID[frame]);
	glClear(GL_COLOR_BUFFER_BIT);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0,WIN_W,WIN_H,0,-1,1);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if(character)
		character->drawCharacter();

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
	glClearColor(0.0, 0.0, 0.0, 1.0); // clear the window screen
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

void initCharacter() {
	character = new Character();
	character->x = WIN_W/2;
	character->y = WIN_H/2;

	Bone* root = new Bone();
	root->name = "root";
	root->w = 25;
	root->h = 100;
	root->pivotX = -25;
	root->pivotY = 0;
	root->tex = texID[1];

	character->root = root;


/*
	Bone* root = new Bone();
	root->name = "root";
	root->w = 100;
	root->h = 100;
	root->pivotX = 0;
	root->pivotY = 0;

	Bone* head = new Bone();
	head->name = "head";
	head->w = 50;
	head->h = 50;
	head->pivotX = -10;
	head->pivotY = -50;
	head->tex = texID[0];

	Bone* torso = new Bone();
	torso->name = "torso";
	torso->w = 25;
	torso->h = 200;
	torso->pivotX = -25;
	torso->pivotY = 0;
	torso->tex = texID[1];

	Bone* leftArm = new Bone();
	leftArm->name = "leftArm";
	leftArm->w = 20;
	leftArm->h = 80;
	leftArm->pivotX = 0;
	leftArm->pivotY = 0;
	leftArm->tex = texID[2];

	Bone* rightArm = new Bone();
	rightArm->name = "rightArm";
	rightArm->w = 20;
	rightArm->h = 80;
	rightArm->pivotX = 0;
	rightArm->pivotY = 0;
	rightArm->tex = texID[3];

	Bone* rightForearm = new Bone();
	rightForearm->name = "rightForearm";
	rightForearm->w = 20;
	rightForearm->h = 80;
	rightForearm->pivotX = 0;
	rightForearm->pivotY = 80;
	rightForearm->tex = texID[3];


	Bone* leftLeg = new Bone();
	leftLeg->name = "leftLeg";
	leftLeg->w = 20;
	leftLeg->h = 80;
	leftLeg->pivotX = 0;
	leftLeg->pivotY = 100;
	leftLeg->tex = texID[4];

	Bone* rightLeg = new Bone();
	rightLeg->name = "rightLeg";
	rightLeg->w = 20;
	rightLeg->h = 80;
	rightLeg->pivotX = 0;
	rightLeg->pivotY = 100;
	rightLeg->tex = texID[5];

	torso->children.push_back(head);
	torso->children.push_back(leftArm);
	torso->children.push_back(rightArm);
	torso->children.push_back(leftLeg);
	torso->children.push_back(rightLeg);
	root->children.push_back(torso);
	rightArm->children.push_back(rightForearm);
	character->root = root;
	

	animation = new Animation();
	animation->addKeyframe(0.05f, {{rightForearm, 0}, {leftArm, 0}, {rightArm, 0}, {leftLeg, 0}, {rightLeg, 0}});
	animation->addKeyframe(0.1f, {{rightForearm, 10}, {leftArm, -30}, {rightArm, 30}, {leftLeg, 30}, {rightLeg, -30}});
	animation->addKeyframe(0.15f, {{rightForearm, 20}, {leftArm, -15}, {rightArm, 15}, {leftLeg, 15}, {rightLeg, -15}});
	animation->addKeyframe(0.2f, {{rightForearm, 30}, {leftArm, 0}, {rightArm, 0}, {leftLeg, 0}, {rightLeg, 0}});
	animation->addKeyframe(0.25f, {{rightForearm, 20}, {leftArm, 15}, {rightArm, -15}, {leftLeg, -15}, {rightLeg, 15}});
	animation->addKeyframe(0.3f, {{rightForearm, 10}, {leftArm, 30}, {rightArm, -30}, {leftLeg, -30}, {rightLeg, 30}});
	animation->addKeyframe(0.35f, {{rightForearm, 0}, {leftArm, 15}, {rightArm, -15}, {leftLeg, -15}, {rightLeg, 15}});
*/
}




void clear(void) {
	glClear(GL_COLOR_BUFFER_BIT);
	glutSwapBuffers();
}








void loadTextures() {
	int i;
	glGenTextures(6, texID); 
	for (i = 0; i < 6; i++) {
		void* imgData; 
		int imgWidth; 
		int imgHeight; 
		FREE_IMAGE_FORMAT format = FreeImage_GetFIFFromFilename(textureFileNames[i]);
		if (format == FIF_UNKNOWN) {
			printf("Unknown file type for texture image file %s\n", textureFileNames[i]);
			continue;
		}
		FIBITMAP* bitmap = FreeImage_Load(format, textureFileNames[i], 0); 
		if (!bitmap) {
			printf("Failed to load image %s\n", textureFileNames[i]);
			continue;
		}
		FIBITMAP* bitmap2 = FreeImage_ConvertTo24Bits(bitmap); 
		FreeImage_Unload(bitmap);
		imgData = FreeImage_GetBits(bitmap2); 
		imgWidth = FreeImage_GetWidth(bitmap2);
		imgHeight = FreeImage_GetHeight(bitmap2);
		if (imgData) {
			printf("Texture image loaded from file %s, size %dx%d\n",
	  textureFileNames[i], imgWidth, imgHeight);
			glBindTexture(GL_TEXTURE_2D, texID[i]); 
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imgWidth, imgHeight, 0, GL_BGR_EXT,
		GL_UNSIGNED_BYTE, imgData);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); 
			glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
		}
		else {
			printf("Failed to get texture data from %s\n", textureFileNames[i]);
		} 
	} 
} 

void timer(int v)
{
	frame++;

	if (frame >= 6) {
		frame = 0;
	}

	glutPostRedisplay();
	glutTimerFunc(10, timer, v); 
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
	initCharacter();
	loadTextures();

	glutSpecialFunc(onSpecialKeyPress);

	glutDisplayFunc(display);                        
	glutMainLoop();                                  
}

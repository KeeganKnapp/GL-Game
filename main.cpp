#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <queue>
#include <FreeImage.h>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "Engine/GameObject.h"
#include "Engine/Scene.h"
#include "Windows/GameWindow.h"
#include "Windows/Window.h"
#include "Windows/ResourcesWindow.h"
#include "Windows/EditorWindow.h"
#include "Components/PhysicsComponent.h"
#include "Engine/PhysicsEngine.h"
#include "Editor/GameObjectPrefab.h"
#include "Rigging/Character.h"
#include "Editor/GameObjectFactory.h"
#include "registry.h"
#include "Rigging/Animation.h"
#include "Rendering/RenderEngine.h"
#include "ui.h"
#include "Rigging/Bone.h"
#include <string>

#define WIN_X 800
#define WIN_Y 800
#define WIN_H 2000
#define WIN_W 3000


float cameraX = 0;
float cameraY = 0;

Bone* mainRootBone;

int frame = 0;
bool displayAxes = false;


Registry<Window, WindowID> windows;
Registry<Component, ComponentID> components;
Registry<GameObjectPrefab, PrefabID> prefabRegistry;

Character* character;
Animation* stand;
Animation* walk;
unsigned int mainCharacter;

unsigned int HierarchyID;
unsigned int ResourcesID;
unsigned int GameWindowID;
unsigned int InspectorID;

unsigned int testID;

GameObject* selectedObject;

std::queue<std::tuple<glm::vec2, int, int>> mouseClicks;

glm::vec2 mouse;

UIFactory& uiFactory = UIFactory::instance();

Scene world;

//PhysicsEngine physicsEngine;
//PhysicsComponent * pcmain;

//RenderEngine * renderEngine;
//CharacterRendererComponent * rendermain;

PhysicsEngine* physicsEngine;
RenderEngine* renderEngine;

//CameraComponent* cam;

std::vector<GameObject*> worldObjects;

int track = 0;

//float deltaTime;
//float lastTime;

float accumulator = 0.0f;
float dt = 0.01667f;

GLuint texID[11];



GameObjectPrefab** prefabsPtr = new GameObjectPrefab*[4];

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

/*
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
*/

void display() {
	glBindTexture(GL_TEXTURE_2D, texID[frame]);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	/*
	glOrtho(
		WIN_W/2,	WIN_W/2,      //left, right
	 	WIN_H/2,	WIN_H/2,	//bottom, top
		-1,	1	    				//near, far
	);
	*/
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	for(auto& [id, objPtr] : windows.getAll()) {
		Window* obj = objPtr.get();
		obj->render({WIN_W, WIN_H});
	}

	/*
	gameWindow->render({WIN_W, WIN_H});
	hierarchy->render({WIN_W, WIN_H});
	inspector->render({WIN_W, WIN_H});
	resources->render({WIN_W, WIN_H});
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


void initGameObjects() {



/*
	ObjectID mainID = physicsEngine.createGameObject(world.componentRegistry);
	auto mainCharacter = physicsEngine.getGameObject(mainID);

	//main character physics
	auto pc = std::make_unique<PhysicsComponent>();
	ComponentID mainCharPhysicsID = mainCharacter->addComponent(
		std::make_unique<PhysicsComponent>()
	);
	pcmain = mainCharacter->getComponent<PhysicsComponent>();
	pcmain->useGravity = true;

	if(mainCharacter->transform) {
		mainCharacter-> transform->scale.y = 300;
		mainCharacter->transform->pos.x = 0;
		mainCharacter-> transform->scale.x = 120;
	}



	mainCharacter->name = "mainCharacter";
	
	auto mainCharRender = std::make_unique<CharacterRendererComponent>(mainRootBone);
	mainCharacter->addComponent(std::move(mainCharRender));

*/
	
/*
	ObjectID cameraID = physicsEngine.createGameObject(world.componentRegistry);
	auto cameraObj = physicsEngine.getGameObject(cameraID);
	cameraObj->name = "camera";

	auto cameraComponent = std::make_unique<CameraComponent>();	
	cameraObj->addComponent(std::move(cameraComponent));
	
	mainCharacter->addChild(cameraID);

	ObjectID floorID = physicsEngine.createGameObject(world.componentRegistry);
	auto floor = physicsEngine.getGameObject(floorID);
	floor->transform->pos.y = 500;
	floor->transform->scale.x = 10000;
	floor->transform->scale.y = 100;
	floor->isSolid = true;
	floor->name = "floor";
	floor->texID = 9;
	auto floorRender = floor->addComponent(std::make_unique<RendererComponent>(9));

	
	ObjectID testID = physicsEngine.createGameObject(world.componentRegistry);
	auto test = physicsEngine.getGameObject(testID);
	test->transform->pos.x = 300;
	test->transform->pos.y = 100;
	test->transform->scale.x = 300;
	test->transform->scale.y = 100;
	test->isSolid = true;
	test->name = "platform0";
	test->texID = 9;
	auto testRender = test->addComponent(std::make_unique<RendererComponent>(9));
*/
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

	mainRootBone = root;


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
	Animation::createAnimationFromJson(walk, "Run", character);

	stand = new Animation();
	Animation::createAnimationFromJson(stand, "Stand", character);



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
	EditorWindow* inspector = dynamic_cast<EditorWindow*>(windows.tryGet(InspectorID));		
	EditorWindow* hierarchy = dynamic_cast<EditorWindow*>(windows.tryGet(HierarchyID));
	GameWindow* gameWindow = dynamic_cast<GameWindow*>(windows.tryGet(GameWindowID));
	ResourcesWindow* resources = dynamic_cast<ResourcesWindow*>(windows.tryGet(ResourcesID));

	world.update(dt);

	if(mouseClicks.size() > 0) {
		
		std::tuple<glm::vec2, int, int> mouseClick = mouseClicks.front();
		mouseClicks.pop();


		hierarchy->onClick(mouseClick);
		inspector->onClick(mouseClick);
		resources->onClick(mouseClick);
		gameWindow->onClick(mouseClick, resources, resources->selectedPrefabID, world);
	}


	if(inspector)   inspector->update(dt, mouse);
	if(hierarchy)   hierarchy->update(dt, mouse);
	if(gameWindow)  gameWindow->update(dt, mouse);
	if(resources)	resources->update(dt, mouse);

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


	initGameObjects();


	renderEngine = new RenderEngine(world.componentRegistry);
	physicsEngine = new PhysicsEngine(world.gameObjectRegistry);



	//send physics engine to render engine for now	
	//renderEngine = new RenderEngine(world.componentRegistry);

	GameWindowID = windows.add(std::make_unique<GameWindow>(
		Rect{{0.25f, 0.3f}, {0.5f, 0.5f}}, 
		"Game",
		renderEngine
	));

	//dynamic_cast<GameWindow*>(windows.tryGet(GameWindowID))->testObject = gameObjects.tryGet(testID);

	HierarchyID = windows.add(std::make_unique<EditorWindow>(
		Rect{{0.0f, 0.0f}, {0.25f, 0.8f}},
		"Hierarchy"
	));

	InspectorID = windows.add(std::make_unique<EditorWindow>(
		Rect{{0.75f, 0.0f}, {0.21f, 0.8f}},
		"Inspector"
	));
	ResourcesID = windows.add(std::make_unique<ResourcesWindow>(
		Rect{{0.25f, 0.0f}, {0.5f, 0.3f}},
		"Resources",
		prefabRegistry
	));

	//load all gameobjects into Hierarchy UI
	auto hierarchy = windows.tryGet(HierarchyID);
	for(auto& [id, ptr] : world.getAllGameObjects()) {
		GameObject* obj = ptr.get();
		UIDefinition uidef {
			.type  =  UIElementType::Button,
			.label = obj->name,
			.children = {},
			.onClickCallback = [id] () {
				auto inspector = windows.tryGet(InspectorID);
				if(inspector) {
				inspector->clearUIElements();
				inspector->addUIElement(
     					UIFactory::createUIForGameObject(id, world.gameObjectRegistry, world.componentRegistry)
				);
				}
				else
					cout << "Inspector window not found!" << endl;
			},
			.onToggleCallback = nullptr,
			.readOnlyValueCallback = nullptr
		};

		UIElementID elID = UIFactory::createUIFromDefinition(uidef);

		hierarchy->addUIElement(elID);	
	}

	//pause/play
		UIDefinition pauseDef {
			.type  =  UIElementType::Button,
			.label = "pause?",
			.children = {},
			.onClickCallback = [] () {
				physicsEngine->enabled = !physicsEngine->enabled;
			},
			.onToggleCallback = nullptr,
			.readOnlyValueCallback = nullptr
		};

	UIElementID pauseID = UIFactory::createUIFromDefinition(pauseDef);
	UIFactory::getUIElement(pauseID)->bounds = {{0.45f, 0.96f}, {0.1f, 0.04f}};

	windows.tryGet(GameWindowID)->addUIElement(pauseID);

	world.start();	


	prefabsPtr[0] = new GameObjectPrefab
	{
		.name = "floor",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab{
			.pos = glm::vec2(0.0f, 500.0f),
			.scale = glm::vec2(10000.0f, 100.0f),
			.rotation = 0.0f
		},
		.physics = PhysicsPrefab{
			.useGravity = false,
			.grounded = false,
			.mass = 1.0f
		},
		.renderer = RendererPrefab{
			.texID = 9
		}
		
	};

	prefabsPtr[1] = new GameObjectPrefab	
	{
		.name = "platform0",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab{
			.pos = glm::vec2(300.0f, 100.0f),
			.scale = glm::vec2(300.0f, 100.0f),
			.rotation = 0.0f
		},
		.physics = PhysicsPrefab{
			.useGravity = false,
			.grounded = false,
			.mass = 1.0f
		},
		.renderer = RendererPrefab{
			.texID = 9
		}
		
	};

	prefabsPtr[2] = new GameObjectPrefab
	{
		.name = "mainCharacter",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab{
			.pos = glm::vec2(0.0f, 0.0f),
			.scale = glm::vec2(120.0f, 300.0f),
			.rotation = 0.0f
		},
		.physics = PhysicsPrefab{
			.useGravity = false,
			.grounded = false,
			.mass = 1.0f
		},
		.characterRenderer = CharacterRendererPrefab{
			.root = mainRootBone
		}
		
	};

	prefabsPtr[3] = new GameObjectPrefab
	{
		.name = "camera",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = false,
		.transform = TransformPrefab{
			.pos = glm::vec2(0.0f, 0.0f),
			.scale = glm::vec2(0.0f, 0.0f),
			.rotation = 0.0f
		},
		.camera = CameraPrefab{
			.pos = {0.0f, 0.0f},
			.scale = {1.0f, 1.0f},
			.rotation = 0.0f
		}
		
	};


	//add prefabs to resources window
	auto resourcesWindow = dynamic_cast<ResourcesWindow*>(windows.tryGet(ResourcesID));
	for(int i = 0; i < 2; i++) {
		resourcesWindow->addPrefab(prefabsPtr[i]);
	}


	//world.load();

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

/*
void onSpecialKeyPress(int key, int x, int y) {
	switch (key) {
		case GLUT_KEY_LEFT:
			//mainCharacter->vx = -300;
			pcmain->velocity.x = -300;
			break;
		case GLUT_KEY_RIGHT:
			pcmain->velocity.x = 300;
			break;
		case GLUT_KEY_UP:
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
			pcmain->velocity.x = 0;
			break;
		case GLUT_KEY_RIGHT:
			pcmain->velocity.x = 0;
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
			pcmain->velocity.x = 0;
			break;
		case 'd':
			pcmain->velocity.x = 0;
			break;
	}
}

void onKeyDown(unsigned char key, int x, int y) {
	switch(key) {
		case 32: //space
			if(pcmain->grounded) {
				pcmain->velocity.y = -700;
			}
			break;
		case 'a':
			pcmain->velocity.x = -300;
			break;
		case 'd':
			pcmain->velocity.x = 300;
			break;
		case 27: //esc
			break;
		case 13: //enter
			break;
	}
}
*/

void mouseDragCallback(int x, int y) {
	mouse.x = x;
	mouse.y = glutGet(GLUT_WINDOW_HEIGHT) - y;
	printf("Mouse drag at: %f, %f\n", mouse.x, mouse.y);
}

void mouseMoveCallback(int x, int y) {
	mouse.x = x;
	mouse.y = glutGet(GLUT_WINDOW_HEIGHT) - y;

    	//printf("Mouse move: %f, %f\n", mouse.x, mouse.y);
	//printf("Window height: %d\n", glutGet(GLUT_WINDOW_HEIGHT));
}

void mouseCallback(int button, int state, int x, int y) {
	int actualY = glutGet(GLUT_WINDOW_HEIGHT) - y;
	mouse.x = x;
	mouse.y = actualY;

	mouseClicks.push(std::tuple(glm::vec2(x,actualY), button, state));
    	printf("Mouse (OpenGL coords): %d, %d\n", x, actualY);
}


int main(int argc, char** argv) {
	
	glutInit(&argc, argv);                          
	glutInitDisplayMode(GLUT_RGB);    
	glutInitWindowSize(WIN_W, WIN_H);                    
	glutInitWindowPosition(WIN_X, WIN_Y);                
	glutCreateWindow("811220952 Keegan Knapp");                

	glutTimerFunc(0, timer, 0);                         
	
	init();
	//glutSpecialFunc(onSpecialKeyPress);
	//glutSpecialUpFunc(onSpecialUp);
	//glutKeyboardFunc(onKeyDown);
	//glutKeyboardUpFunc(onKeyUp);
	glutMouseFunc(mouseCallback);
	glutPassiveMotionFunc(mouseMoveCallback);
	glutMotionFunc(mouseDragCallback);

	glutDisplayFunc(display);                        
	glutMainLoop();                                  
}

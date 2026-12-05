#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <queue>
#include <FreeImage.h>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <cctype>

#include "Components/ControlsComponent.h"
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
#include "Input/InputManager.h"
#include "Editor/GameObjectFactory.h"
#include "registry.h"
#include "Rigging/Animation.h"
#include "Rendering/RenderEngine.h"
#include "ui.h"
#include "Rigging/Bone.h"

#define WIN_X 800
#define WIN_Y 800
#define WIN_H 1080
#define WIN_W 1920

enum class AppMode {
	Editing,
	Title,
	Playing,
	Paused,
	Won,
	GameOver
};

AppMode appMode = AppMode::Editing;

bool pendingHierarchyReload = false;

UIElementID pauseScreenID = 0;
UIElementID titleScreenID = 0;
UIElementID winScreenID = 0;
UIElementID gameOverScreenID = 0;
UIElementID timerUIID = 0;

float gameTimer = 0.0f;
float gameTimeLimit = 120.0f;

Rect hiddenScreen   = {{0.0f, 0.0f}, {0.0f, 0.0f}};
Rect centeredScreen = {{0.18f, 0.18f}, {0.64f, 0.64f}};
Rect timerVisible   = {{0.02f, 0.90f}, {0.22f, 0.08f}};

int gWindowWidth = 1920;
int gWindowHeight = 1080;

float cameraX = 0;
float cameraY = 0;

Bone* mainRootBone = nullptr;

int frame = 0;
bool displayAxes = false;

static Bone root;
static Bone finish;

Registry<Window, WindowID> windows;
Registry<Component, ComponentID> components;
Registry<GameObjectPrefab, PrefabID> prefabRegistry;

Character* character = nullptr;
Animation* stand = nullptr;
Animation* walk = nullptr;

unsigned int mainCharacter = 0;

unsigned int HierarchyID = 0;
unsigned int ResourcesID = 0;
unsigned int GameWindowID = 0;
unsigned int InspectorID = 0;
unsigned int ToolBarID = 0;

unsigned int testID = 0;

GameObject* selectedObject = nullptr;

std::unordered_map<ComponentID, Animation*> animations;

std::queue<std::tuple<glm::vec2, int, int>> mouseClicks;

glm::vec2 mouse;

UIFactory& uiFactory = UIFactory::instance();

InputManager inputManager;

Scene world;
json save;

PhysicsEngine* physicsEngine = nullptr;
RenderEngine* renderEngine = nullptr;

std::vector<GameObject*> worldObjects;

int track = 0;

float accumulator = 0.0f;
float dt = 0.008335f;

GLuint texID[11];
std::unordered_map<std::string, GLuint> textures;

Animation* animation = nullptr;

GameObjectPrefab** prefabsPtr = new GameObjectPrefab*[12];

std::string textureFileNames[11] = {
	"Head.PNG",
	"Torso.PNG",
	"Arm.PNG",
	"Forearm.PNG",
	"Thigh.PNG",
	"Shin.PNG",
	"Foot.PNG",
	"Neck.PNG",
	"Brick.png",
	"Banana.png",
	"Finish.png"
};

bool isEditing();
bool isGameSimulating();
void setUIScreenVisible(UIElementID id, bool visible);
void updateGameScreens();
void enterEditingMode();
void enterTitleMode();
void startGameFromTitle();
void pauseGame();
void resumeGame();
void winGame();
void gameOver();
void checkFinishTrigger();
void reloadHierarchy();
void display();
void reshape(int w, int h);
void nextTrack();
void initGameObjects();
GLuint getTexID(std::string name);
void initCharacter();
void clear(void);
void loadTextures();
void editor();
void sim();
void init(void);
void timer(int v);

bool isEditing() {
	return appMode == AppMode::Editing;
}

bool isGameSimulating() {
	return appMode == AppMode::Playing;
}

void setUIScreenVisible(UIElementID id, bool visible) {
	UIElement* el = UIFactory::getUIElement(id);
	if (!el) return;

	el->bounds = visible ? centeredScreen : hiddenScreen;
}

void updateGameScreens() {
	setUIScreenVisible(titleScreenID, appMode == AppMode::Title);
	setUIScreenVisible(pauseScreenID, appMode == AppMode::Paused);
	setUIScreenVisible(winScreenID, appMode == AppMode::Won);
	setUIScreenVisible(gameOverScreenID, appMode == AppMode::GameOver);

	UIElement* timerUI = UIFactory::getUIElement(timerUIID);
	if (timerUI) {
		if (appMode == AppMode::Playing || appMode == AppMode::Paused) {
			timerUI->bounds = timerVisible;
		}
		else {
			timerUI->bounds = hiddenScreen;
		}
	}
}

void enterEditingMode() {
	if (!physicsEngine || !renderEngine) return;

	renderEngine->camera = nullptr;

	for (auto& [id, anim] : animations) {
		delete anim;
	}
	animations.clear();

	world.deserializeInto(save, textures);
	pendingHierarchyReload = true;

	appMode = AppMode::Editing;

	physicsEngine->enabled = false;
	renderEngine->paused = true;
	world.paused = true;

	gameTimer = 0.0f;
	accumulator = 0.0f;

	Mix_PauseMusic();
	updateGameScreens();
}

void enterTitleMode() {
	if (!physicsEngine || !renderEngine) return;

	save = world.serializeScene();

	appMode = AppMode::Title;

	physicsEngine->enabled = false;
	renderEngine->paused = true;
	world.paused = true;

	gameTimer = 0.0f;
	accumulator = 0.0f;

	Mix_PauseMusic();
	updateGameScreens();
}

void startGameFromTitle() {
	if (!physicsEngine || !renderEngine) return;

	for (auto& [id, anim] : animations) {
		delete anim;
	}
	animations.clear();

	world.deserializeInto(save, textures);
	world.setInputManager(inputManager);
	world.start();

	renderEngine->camera = nullptr;   
	pendingHierarchyReload = true;

	appMode = AppMode::Playing;

	physicsEngine->enabled = true;
	renderEngine->paused = false;
	world.paused = false;

	gameTimer = 0.0f;
	accumulator = 0.0f;

	Mix_ResumeMusic();
	updateGameScreens();
}

void pauseGame() {
	if (appMode != AppMode::Playing) return;
	if (!physicsEngine || !renderEngine) return;

	appMode = AppMode::Paused;

	physicsEngine->enabled = false;
	renderEngine->paused = true;
	world.paused = true;

	Mix_PauseMusic();
	updateGameScreens();
}

void resumeGame() {
	if (appMode != AppMode::Paused) return;
	if (!physicsEngine || !renderEngine) return;

	appMode = AppMode::Playing;

	physicsEngine->enabled = true;
	renderEngine->paused = false;
	world.paused = false;

	Mix_ResumeMusic();
	updateGameScreens();
}

void winGame() {
	if (appMode != AppMode::Playing) return;
	if (!physicsEngine || !renderEngine) return;

	appMode = AppMode::Won;

	physicsEngine->enabled = false;
	renderEngine->paused = true;
	world.paused = true;

	Mix_PauseMusic();
	updateGameScreens();
}

void gameOver() {
	if (appMode != AppMode::Playing) return;
	if (!physicsEngine || !renderEngine) return;

	appMode = AppMode::GameOver;

	physicsEngine->enabled = false;
	renderEngine->paused = true;
	world.paused = true;

	Mix_PauseMusic();
	updateGameScreens();
}

void reloadHierarchy() {
	EditorWindow* hierarchy = dynamic_cast<EditorWindow*>(windows.tryGet(HierarchyID));
	if (!hierarchy) return;

	hierarchy->clearUIElements();

	for (ObjectID gobjId : world.getAllGameObjects()) {
		UIElementID uiId = UIFactory::createUIForHierarchy(gobjId, world);

		if (uiId != 0 && UIFactory::getUIElement(uiId)) {
			hierarchy->addUIElement(uiId);
		}
	}

	UIFactory::removeQueuedElements();
}

void display() {
	glBindTexture(GL_TEXTURE_2D, texID[frame]);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	EditorWindow* inspector = dynamic_cast<EditorWindow*>(windows.tryGet(InspectorID));		
	EditorWindow* hierarchy = dynamic_cast<EditorWindow*>(windows.tryGet(HierarchyID));
	GameWindow* gameWindow = dynamic_cast<GameWindow*>(windows.tryGet(GameWindowID));
	ResourcesWindow* resources = dynamic_cast<ResourcesWindow*>(windows.tryGet(ResourcesID));
	EditorWindow* toolBar = dynamic_cast<EditorWindow*>(windows.tryGet(ToolBarID));

	if (hierarchy) hierarchy->render({gWindowWidth, gWindowHeight});
	if (resources) resources->render({gWindowWidth, gWindowHeight});
	if (inspector) inspector->render({gWindowWidth, gWindowHeight});
	if (gameWindow) gameWindow->render({gWindowWidth, gWindowHeight});
	if (toolBar) toolBar->render({gWindowWidth, gWindowHeight});

}

void reshape(int w, int h) {
	gWindowWidth = w;
	gWindowHeight = h;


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

}

GLuint getTexID(std::string name) {
	return (textures.find(name) != textures.end()) ? textures.find(name)->second : -1;
}

void initCharacter() {
	character = new Character();

	root.name = "root";
	root.w = 100;
	root.h = 100;
	root.originX = 50;
	root.originY = 50;
	root.pivotX = 0;
	root.pivotY = 50;

	Bone* torso = new Bone();
	torso->layer = 5;
	torso->name = "torso";
	torso->textureName = "Torso";
	torso->w = 100;
	torso->h = 100;
	torso->originX = 50;
	torso->originY = 0;
	torso->pivotX = 0;
	torso->pivotY = -125;
	torso->parent = &root;
	torso->tex = getTexID(torso->textureName);

	Bone* head = new Bone();
	head->name = "head";
	head->textureName = "Head";
	head->layer = 5;
	head->w = 100;
	head->h = 100;
	head->originX = 50;
	head->originY = 100;
	head->pivotX = 5;
	head->pivotY = 8;
	head->tex = getTexID(head->textureName);

	Bone* neck = new Bone();
	neck->layer = 4;
	neck->name = "neck";
	neck->textureName = "Neck";
	neck->w = 100;
	neck->h = 100;
	neck->originX = 50;
	neck->originY = 70;
	neck->pivotX = 0;
	neck->pivotY = 25;
	neck->parent = torso;
	neck->tex = getTexID(neck->textureName);

	Bone* leftArm = new Bone();
	leftArm->name = "leftArm";
	leftArm->textureName = "Arm";
	leftArm->layer = 2;
	leftArm->w = 100;
	leftArm->h = 100;
	leftArm->pivotX = 0;
	leftArm->pivotY = 20;
	leftArm->originX = 50;
	leftArm->originY = 30;
	leftArm->tex = getTexID(leftArm->textureName);

	Bone* leftForearm = new Bone();
	leftForearm->name = "leftForearm";
	leftForearm->textureName = "Forearm";
	leftForearm->layer = 1;
	leftForearm->w = 100;
	leftForearm->h = 100;
	leftForearm->pivotX = -7;
	leftForearm->pivotY = 35;
	leftForearm->originX = 40;
	leftForearm->originY = 25;
	leftForearm->tex = getTexID(leftForearm->textureName);

	Bone* rightForearm = new Bone();
	rightForearm->name = "rightForearm";
	rightForearm->textureName = "Forearm";
	rightForearm->layer = 6;
	rightForearm->w = 100;
	rightForearm->h = 100;
	rightForearm->pivotX = -7;
	rightForearm->pivotY = 35;
	rightForearm->originX = 40;
	rightForearm->originY = 25;
	rightForearm->tex = getTexID(rightForearm->textureName);

	Bone* rightArm = new Bone();
	rightArm->name = "rightArm";
	rightArm->textureName = "Arm";
	rightArm->layer = 7;
	rightArm->w = 100;
	rightArm->h = 100;
	rightArm->pivotX = 0;
	rightArm->pivotY = 20;
	rightArm->originX = 50;
	rightArm->originY = 30;
	rightArm->tex = getTexID(rightArm->textureName);

	Bone* leftLeg = new Bone();
	leftLeg->name = "leftLeg";
	leftLeg->textureName = "Thigh";
	leftLeg->layer = 4;
	leftLeg->w = 100;
	leftLeg->h = 100;
	leftLeg->pivotX = 0;
	leftLeg->pivotY = 100;
	leftLeg->originX = 50;
	leftLeg->originY = 30;
	leftLeg->tex = getTexID(leftLeg->textureName);

	Bone* rightLeg = new Bone();
	rightLeg->name = "rightLeg";
	rightLeg->textureName = "Thigh";
	rightLeg->layer = 5;
	rightLeg->w = 100;
	rightLeg->h = 100;
	rightLeg->pivotX = 0;
	rightLeg->pivotY = 100;
	rightLeg->originX = 50;
	rightLeg->originY = 30;
	rightLeg->tex = getTexID(rightLeg->textureName);

	Bone* rightShin = new Bone();
	rightShin->name = "rightShin";
	rightShin->textureName = "Shin";
	rightShin->layer = 4;
	rightShin->w = 100;
	rightShin->h = 100;
	rightShin->pivotX = 0;
	rightShin->pivotY = 45;
	rightShin->originX = 45;
	rightShin->originY = 20;
	rightShin->tex = getTexID(rightShin->textureName);

	Bone* leftShin = new Bone();
	leftShin->name = "leftShin";
	leftShin->textureName = "Shin";
	leftShin->layer = 4;
	leftShin->w = 100;
	leftShin->h = 100;
	leftShin->pivotX = 0;
	leftShin->pivotY = 45;
	leftShin->originX = 45;
	leftShin->originY = 20;
	leftShin->tex = getTexID(leftShin->textureName);

	Bone* rightFoot = new Bone();
	rightFoot->name = "rightFoot";
	rightFoot->textureName = "Foot";
	rightFoot->layer = 6;
	rightFoot->w = 100;
	rightFoot->h = 100;
	rightFoot->pivotX = -5;
	rightFoot->pivotY = 60;
	rightFoot->originX = 30;
	rightFoot->originY = 40;
	rightFoot->tex = getTexID(rightFoot->textureName);

	Bone* leftFoot = new Bone();
	leftFoot->name = "leftFoot";
	leftFoot->textureName = "Foot";
	leftFoot->layer = 5;
	leftFoot->w = 100;
	leftFoot->h = 100;
	leftFoot->pivotX = -5;
	leftFoot->pivotY = 60;
	leftFoot->originX = 30;
	leftFoot->originY = 40;
	leftFoot->tex = textures[leftFoot->textureName];

	torso->children.push_back(leftArm);
	torso->children.push_back(rightArm);
	torso->children.push_back(leftLeg);
	torso->children.push_back(rightLeg);

	root.children.push_back(torso);

	character->root = &root;

	rightLeg->children.push_back(rightShin);
	leftLeg->children.push_back(leftShin);

	rightShin->children.push_back(rightFoot);
	leftShin->children.push_back(leftFoot);

	leftArm->children.push_back(leftForearm);
	rightArm->children.push_back(rightForearm);

	torso->children.push_back(neck);
	neck->children.push_back(head);

	walk = new Animation();
	Animation::createAnimationFromJson(walk, "Run", &root);

	stand = new Animation();
	Animation::createAnimationFromJson(stand, "Stand", &root);

	finish.name = "finish";
	finish.textureName = "Finish";
	finish.layer = 6;
	finish.w = 200;
	finish.h = 200;
	finish.tex = getTexID(finish.textureName);
}

void clear(void) {
	glClear(GL_COLOR_BUFFER_BIT);
}

void loadTextures() {
	int texLength = 11;
	glGenTextures(texLength, texID);

	for (int i = 0; i < texLength; i++) {
		std::string baseName = textureFileNames[i];
		std::string fullPath = "Sprites/" + baseName;
		const char* fullPathC = fullPath.c_str();

		printf("Trying to load: %s\n", fullPathC);

		FREE_IMAGE_FORMAT format = FreeImage_GetFileType(fullPathC, 0);
		if (format == FIF_UNKNOWN) {
			format = FreeImage_GetFIFFromFilename(fullPathC);
		}

		if (format == FIF_UNKNOWN) {
			printf("Unknown file type for texture image file %s\n", fullPathC);
			continue;
		}

		FIBITMAP* bitmap = FreeImage_Load(format, fullPathC, 0);
		if (!bitmap) {
			printf("Failed to load image %s\n", fullPathC);
			continue;
		}

		FIBITMAP* bitmap2 = FreeImage_ConvertTo32Bits(bitmap);
		FreeImage_Unload(bitmap);

		if (!bitmap2) {
			printf("Failed to convert image to 32 bits: %s\n", fullPathC);
			continue;
		}

		void* imgData = FreeImage_GetBits(bitmap2);
		int imgWidth = FreeImage_GetWidth(bitmap2);
		int imgHeight = FreeImage_GetHeight(bitmap2);

		if (!imgData) {
			printf("Failed to get texture data from %s\n", fullPathC);
			FreeImage_Unload(bitmap2);
			continue;
		}

		std::string finalName = baseName.substr(0, baseName.find_last_of('.'));

		printf("Loaded %s, size %dx%d\n", finalName.c_str(), imgWidth, imgHeight);

		textures[finalName] = texID[i];

		glBindTexture(GL_TEXTURE_2D, textures[finalName]);

		glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RGBA,
			imgWidth,
			imgHeight,
			0,
			GL_BGRA_EXT,
			GL_UNSIGNED_BYTE,
			imgData
		);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

		FreeImage_Unload(bitmap2);
	}
}

void editor() {
	inputManager.update(dt);

	EditorWindow* inspector = dynamic_cast<EditorWindow*>(windows.tryGet(InspectorID));		
	EditorWindow* hierarchy = dynamic_cast<EditorWindow*>(windows.tryGet(HierarchyID));
	GameWindow* gameWindow = dynamic_cast<GameWindow*>(windows.tryGet(GameWindowID));
	ResourcesWindow* resources = dynamic_cast<ResourcesWindow*>(windows.tryGet(ResourcesID));
	EditorWindow* toolBar = dynamic_cast<EditorWindow*>(windows.tryGet(ToolBarID));

	if (!inspector || !hierarchy || !gameWindow || !resources || !toolBar) {
		return;
	}

	if (isEditing()) {
		if (inputManager.isKeyDown('w')) renderEngine->pausedCamera.pos.y -= 10;
		if (inputManager.isKeyDown('a')) renderEngine->pausedCamera.pos.x -= 10;
		if (inputManager.isKeyDown('s')) renderEngine->pausedCamera.pos.y += 10;
		if (inputManager.isKeyDown('d')) renderEngine->pausedCamera.pos.x += 10;

		if (inputManager.isKeyDown(127)) {
			world.removeGameObject(gameWindow->selectedObjectID);
		}
	}

	if (inputManager.wasKeyReleased('g')) {
		if (appMode == AppMode::Title) {
			startGameFromTitle();
		}
		else if (appMode == AppMode::Won || appMode == AppMode::GameOver) {
			enterTitleMode();
		}
	}

	if (inputManager.wasKeyReleased('p')) {
		if (appMode == AppMode::Playing) {
			pauseGame();
		}
		else if (appMode == AppMode::Paused) {
			resumeGame();
		}
	}

	if (inputManager.wasKeyReleased(27)) {
		if (appMode == AppMode::Playing) {
			pauseGame();
		}
		else if (appMode == AppMode::Paused) {
			resumeGame();
		}
	}


	inspector->update(dt, inputManager);
	hierarchy->update(dt, inputManager);
	gameWindow->update(dt, inputManager);
	resources->update(dt, inputManager);
	toolBar->update(dt, inputManager);

	hierarchy->onClick(inputManager);
	inspector->onClick(inputManager);
	resources->onClick(inputManager);
	toolBar->onClick(inputManager);

	if (isEditing()) {
		gameWindow->onClick(inputManager, prefabRegistry);
	}
	else {
		gameWindow->onClick(inputManager);
	}

	if (pendingHierarchyReload) {
		pendingHierarchyReload = false;
		reloadHierarchy();
	}

	if (renderEngine) {
		renderEngine->update(dt);
	}
}

void checkFinishTrigger() {
	for (ComponentID id : world.getAllTComponents<ControlsComponent>()) {
		ControlsComponent* comp = dynamic_cast<ControlsComponent*>(world.tryGetComponent(id));

		if (!comp || !comp->owner) continue;

		for (ObjectID gobjId : world.getAllGameObjects()) {
			GameObject* gobj = world.tryGetGameObject(gobjId);

			if (!gobj) continue;
			if (gobj->name != "finish") continue;

			float dx = std::abs(comp->owner->transform.pos.x - gobj->transform.pos.x);
			float dy = std::abs(comp->owner->transform.pos.y - gobj->transform.pos.y);

			if (dx < 80.0f && dy < 120.0f) {
				winGame();
				return;
			}
		}
	}
}

void sim() {
	if (!isGameSimulating()) {
		return;
	}

	gameTimer += dt;

	if (gameTimer >= gameTimeLimit) {
		gameOver();
		return;
	}

	world.update(dt);

	if (walk && !renderEngine->paused) {
		walk->update(dt);
		walk->applyKeyframe();
	}

	if (physicsEngine) {
		physicsEngine->update(dt);
	}

	checkFinishTrigger();

	for (ComponentID id : world.getAllTComponents<CharacterRendererComponent>()) {
		CharacterRendererComponent* comp =
			dynamic_cast<CharacterRendererComponent*>(world.tryGetComponent(id));

		if (!comp) continue;
		if (!comp->root) continue;

		if (!animations.contains(id)) {
			Animation* a = new Animation();
			Animation::createAnimationFromJson(a, "Run", comp->root);
			animations[id] = a;
		}

		Animation* a = animations[id];

		if (a) {
			a->update(dt);
			a->applyKeyframe();
		}
	}
}

void init(void) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glClearColor(1.0, 1.0, 1.0, 1.0);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

	if (SDL_Init(SDL_INIT_AUDIO) < 0) {
		printf("Failed to initialize SDL: %s\n", SDL_GetError());
		return;
	}

	if (Mix_Init(MIX_INIT_MP3) < 0) {
		std::cout << "Could not initialize mixer" << std::endl;
	}

	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
		printf("Failed to initialize SDL_mixer: %s\n", Mix_GetError());
		SDL_Quit();
		return;
	}

	FreeImage_Initialise();
	loadTextures();

	world = Scene::loadSceneFromFile("Resources/saved_scene.json", textures);
	world.setInputManager(inputManager);
	world.start();

	save = world.serializeScene();
	pendingHierarchyReload = true;

	initCharacter();

	renderEngine = new RenderEngine(world);
	physicsEngine = new PhysicsEngine(world);

	physicsEngine->enabled = false;
	renderEngine->paused = true;
	world.paused = true;

	GameWindowID = windows.add(std::make_unique<GameWindow>(
		Rect{{0.25f, 0.3f}, {0.5f, 0.65f}},
		"Game",
		renderEngine,
		world
	));

	HierarchyID = windows.add(std::make_unique<EditorWindow>(
		Rect{{0.0f, 0.0f}, {0.25f, 0.95f}},
		"Hierarchy"
	));

	InspectorID = windows.add(std::make_unique<EditorWindow>(
		Rect{{0.75f, 0.0f}, {0.25f, 0.95f}},
		"Inspector"
	));

	ResourcesID = windows.add(std::make_unique<ResourcesWindow>(
		Rect{{0.25f, 0.0f}, {0.5f, 0.3f}},
		"Resources",
		prefabRegistry
	));

	ToolBarID = windows.add(std::make_unique<EditorWindow>(
		Rect{{0.0f, 0.95f}, {1.0f, 0.05f}},
		"Tools"
	));

	EditorWindow* inspector = dynamic_cast<EditorWindow*>(windows.tryGet(InspectorID));		
	EditorWindow* hierarchy = dynamic_cast<EditorWindow*>(windows.tryGet(HierarchyID));
	GameWindow* gameWindow = dynamic_cast<GameWindow*>(windows.tryGet(GameWindowID));
	ResourcesWindow* resources = dynamic_cast<ResourcesWindow*>(windows.tryGet(ResourcesID));
	EditorWindow* toolBar = dynamic_cast<EditorWindow*>(windows.tryGet(ToolBarID));

	if (!inspector || !hierarchy || !gameWindow || !resources || !toolBar) {
		std::cout << "[init] Failed creating editor windows\n";
		return;
	}

	resources->subscribeToClickUI(
		[gameWindow] (PrefabID id) {
			if (gameWindow) {
				gameWindow->UIClickHandler(id);
			}
		}
	);

	world.subscribeToGameObjectAdded(
		[] (ObjectID id) {
			pendingHierarchyReload = true;
		}
	);

	hierarchy->subscribeToClickUI(
		[] (UIElementID id) {
			UIElement* raw = UIFactory::getUIElement(id);
			UIValueButton* button = dynamic_cast<UIValueButton*>(raw);

			if (!button) {
				return;
			}

			ObjectID gobjID = button->value;
			GameObject* gobj = world.tryGetGameObject(gobjID);

			if (!gobj) {
				std::cout << "Hierarchy object to focus on non existent\n";
				return;
			}

			renderEngine->selectedObjectID = gobjID;
			renderEngine->pausedCamera.pos = gobj->transform.pos;
		}
	);

	hierarchy->subscribeToClickUI(
		[inspector] (UIElementID id) {
			UIElement* raw = UIFactory::getUIElement(id);
			UIValueButton* button = dynamic_cast<UIValueButton*>(raw);

			if (!button || !inspector) {
				return;
			}

			ObjectID gobjID = button->value;

			UIElementID elID = UIFactory::createUIForGameObject(gobjID, world);
			inspector->clearUIElements();
			inspector->addUIElement(elID);
		}
	);

	gameWindow->subscribeToClickUI(
		[inspector, gameWindow] (UIElementID id) {
			if (!inspector || !gameWindow) return;

			ObjectID gobjID = gameWindow->dragObjectID;
			if (gobjID == 0) return;

			UIElementID elID = UIFactory::createUIForGameObject(gobjID, world);
			inspector->clearUIElements();
			inspector->addUIElement(elID);
		}
	);

	gameWindow->subscribeToClickUI(
		[gameWindow] (UIElementID id) {
			if (!gameWindow) return;

			ObjectID gobjID = gameWindow->selectedObjectID;
			if (gobjID == 0) return;

			world.setSelectedGameObject(gobjID);
		}
	);

	UIDefinition playStopDef {
		.type  = UIElementType::Button,
		.label = "Play/Stop",
		.children = {},
		.onClickCallback = [&] () {
			if (appMode == AppMode::Editing) {
				enterTitleMode();
			}
			else {
				enterEditingMode();
			}
		}
	};

	UIElementID playStopID = UIFactory::createUIFromDefinition(playStopDef);

	if (UIElement* playStop = UIFactory::getUIElement(playStopID)) {
		playStop->bounds = {{0.35f, 0.95f}, {0.3f, 0.05f}};
	}

	gameWindow->addUIElement(playStopID);

	auto textField = [] (std::string label, std::string value) {
		return UIDefinition {
			.type = UIElementType::ReadOnlyField,
			.label = label,
			.children = {},
			.readOnlyValueCallback = [value] () {
				return value;
			}
		};
	};

	UIDefinition titleScreenDef {
		.type = UIElementType::Container,
		.label = "Mario Game",
		.children = std::vector<UIDefinition>{
			textField("MARIO GAME", ""),
			textField("Press G", "Start Game"),
			textField("Move", "A/D"),
			textField("Jump", "Space"),
			textField("Pause", "P"),
			textField("Goal", "Reach the finish")
		}
	};

	titleScreenID = UIFactory::createUIFromDefinition(titleScreenDef);

	if (UIContainer* titleScreen = dynamic_cast<UIContainer*>(UIFactory::getUIElement(titleScreenID))) {
		titleScreen->showHeader = false;
		titleScreen->layout.rowHeightPx = 55.0f;
		titleScreen->layout.spacingPx = 8.0f;
		titleScreen->layout.paddingPx = 20.0f;
		titleScreen->bounds = hiddenScreen;
	}

	gameWindow->addUIElement(titleScreenID);

	UIDefinition pauseScreenDef {
		.type = UIElementType::Container,
		.label = "Paused",
		.children = std::vector<UIDefinition>{
			textField("PAUSED", ""),
			textField("Press P", "Resume"),
			textField("Press ESC", "Resume")
		}
	};

	pauseScreenID = UIFactory::createUIFromDefinition(pauseScreenDef);

	if (UIContainer* pauseScreen = dynamic_cast<UIContainer*>(UIFactory::getUIElement(pauseScreenID))) {
		pauseScreen->showHeader = false;
		pauseScreen->layout.rowHeightPx = 55.0f;
		pauseScreen->layout.spacingPx = 8.0f;
		pauseScreen->layout.paddingPx = 20.0f;
		pauseScreen->bounds = hiddenScreen;
	}

	gameWindow->addUIElement(pauseScreenID);

	UIDefinition winScreenDef {
		.type = UIElementType::Container,
		.label = "Win",
		.children = std::vector<UIDefinition>{
			textField("YOU WIN!", ""),
			textField("Press G", "Restart")
		}
	};

	winScreenID = UIFactory::createUIFromDefinition(winScreenDef);

	if (UIContainer* winScreen = dynamic_cast<UIContainer*>(UIFactory::getUIElement(winScreenID))) {
		winScreen->showHeader = false;
		winScreen->layout.rowHeightPx = 55.0f;
		winScreen->layout.spacingPx = 8.0f;
		winScreen->layout.paddingPx = 20.0f;
		winScreen->bounds = hiddenScreen;
	}

	gameWindow->addUIElement(winScreenID);

	UIDefinition gameOverScreenDef {
		.type = UIElementType::Container,
		.label = "Game Over",
		.children = std::vector<UIDefinition>{
			textField("GAME OVER", ""),
			textField("Press G", "Restart")
		}
	};

	gameOverScreenID = UIFactory::createUIFromDefinition(gameOverScreenDef);

	if (UIContainer* gameOverScreen = dynamic_cast<UIContainer*>(UIFactory::getUIElement(gameOverScreenID))) {
		gameOverScreen->showHeader = false;
		gameOverScreen->layout.rowHeightPx = 55.0f;
		gameOverScreen->layout.spacingPx = 8.0f;
		gameOverScreen->layout.paddingPx = 20.0f;
		gameOverScreen->bounds = hiddenScreen;
	}

	gameWindow->addUIElement(gameOverScreenID);

	UIDefinition timerDef {
		.type = UIElementType::ReadOnlyField,
		.label = "Time",
		.children = {},
		.readOnlyValueCallback = [] () {
			int remaining = std::max(0, (int)(gameTimeLimit - gameTimer));
			return std::to_string(remaining);
		}
	};

	timerUIID = UIFactory::createUIFromDefinition(timerDef);

	if (UIElement* timerUI = UIFactory::getUIElement(timerUIID)) {
		timerUI->bounds = hiddenScreen;
	}

	gameWindow->addUIElement(timerUIID);

	prefabsPtr[0] = new GameObjectPrefab {
		.name = "floor",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 500.0f),
			glm::vec2(10000.0f, 100.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	prefabsPtr[1] = new GameObjectPrefab {
		.name = "platform0",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(300.0f, 100.0f),
			glm::vec2(300.0f, 100.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	prefabsPtr[2] = new GameObjectPrefab {
		.name = "mainCharacter",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(120.0f, 300.0f),
			0.0f
		),
		.physics = PhysicsPrefab(
			true,
			false,
			1.0f
		),
		.characterRenderer = CharacterRendererPrefab(
			&root
		),
		.camera = CameraPrefab(
			{0.0f, 0.0f},
			{1.0f, 1.0f},
			0.0f
		),
		.controls = ControlsPrefab()
	};

	prefabsPtr[3] = new GameObjectPrefab {
		.name = "enemy",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(120.0f, 300.0f),
			0.0f
		),
		.physics = PhysicsPrefab(
			true,
			false,
			1.0f
		),
		.characterRenderer = CharacterRendererPrefab(
			&root
		),
		.enemy = EnemyPrefab()
	};

	prefabsPtr[4] = new GameObjectPrefab {
		.name = "finish",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = false,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(100.0f, 100.0f),
			0.0f
		),
		.characterRenderer = CharacterRendererPrefab(
			&finish
		)
	};

	prefabsPtr[5] = new GameObjectPrefab {
		.name = "smallWall",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(80.0f, 220.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	prefabsPtr[6] = new GameObjectPrefab {
		.name = "mediumWall",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(100.0f, 400.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	prefabsPtr[7] = new GameObjectPrefab {
		.name = "tallWall",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(120.0f, 700.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	prefabsPtr[8] = new GameObjectPrefab {
		.name = "thinWall",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(45.0f, 450.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	prefabsPtr[9] = new GameObjectPrefab {
		.name = "widePlatform",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(600.0f, 80.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	prefabsPtr[10] = new GameObjectPrefab {
		.name = "floatingBlock",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(120.0f, 120.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	prefabsPtr[11] = new GameObjectPrefab {
		.name = "longGround",
		.repeatX = 64.0f,
		.repeatY = 64.0f,
		.isSolid = true,
		.transform = TransformPrefab(
			glm::vec2(0.0f, 0.0f),
			glm::vec2(1800.0f, 100.0f),
			0.0f
		),
		.renderer = RendererPrefab(
			getTexID("Brick"),
			"Brick"
		)
	};

	ResourcesWindow* resourcesWindow = dynamic_cast<ResourcesWindow*>(windows.tryGet(ResourcesID));

	if (resourcesWindow) {
		for (int i = 0; i <= 11; i++) {
			resourcesWindow->addPrefab(prefabsPtr[i]);
		}
	}

	UIDefinition fileDef {
		.type  = UIElementType::ExpansionPanel,
		.label = "File",
		.children = std::vector<UIDefinition>{
			UIDefinition{
				.type = UIElementType::Button,
				.label = "Quit",
				.onClickCallback = [] () {
					std::quick_exit(0);
				}
			},
			UIDefinition{
				.type = UIElementType::Button,
				.label = "Save Scene",
				.onClickCallback = [] () {
					if (appMode == AppMode::Editing) {
						Scene::saveJsonScene(world.serializeScene(), "Resources/saved_scene.json");
					}
				}
			}
		}
	};

	UIDefinition helpDef {
		.type  = UIElementType::ExpansionPanel,
		.label = "Help",
		.children = std::vector<UIDefinition>{
			UIDefinition{
				.type = UIElementType::Button,
				.label = "Controls",
				.onClickCallback = [] () {
					std::cout << "Controls:" << std::endl;
					std::cout << "WASD: move camera while editing" << std::endl;
					std::cout << "Play/Stop button: enter or exit play mode" << std::endl;
					std::cout << "G: start game on title screen / restart after win or game over" << std::endl;
					std::cout << "P: pause/resume during gameplay" << std::endl;
					std::cout << "ESC: pause/resume during gameplay" << std::endl;
					std::cout << "A/D: move controlled player during gameplay" << std::endl;
					std::cout << "Space: jump controlled player" << std::endl;
					std::cout << "X: toggle axes" << std::endl;
				}
			},
			UIDefinition{
				.type = UIElementType::Button,
				.label = "About",
				.onClickCallback = [] () {
					std::cout << "About:\n";
					std::cout << "This is a custom 2D game/editor engine with component-based game objects, custom UI, scene saving/loading, gameplay mode, title screen, pause screen, and win/game over states." << std::endl;
				}
			},
			UIDefinition{
				.type = UIElementType::Button,
				.label = "Contact Support",
				.onClickCallback = [] () {
					std::cout << "Support is asleep, please be happy with what you have" << std::endl;
				}
			}
		}
	};

	toolBar->addUIElement(UIFactory::createUIFromDefinition(fileDef));
	toolBar->addUIElement(UIFactory::createUIFromDefinition(helpDef));
	toolBar->setHorizontalLayout();

	Mix_Music* music = nullptr;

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
	Mix_PauseMusic();

	appMode = AppMode::Editing;
	updateGameScreens();
}

void timer(int v)
{
	static double lastTime = glfwGetTime();
	double currentTime = glfwGetTime();

	float frameTime = (float)(currentTime - lastTime);
	lastTime = currentTime;

	if (frameTime > 0.25f) {
		frameTime = 0.25f;
	}

	editor();

	if (isGameSimulating()) {
		accumulator += frameTime;

		while (accumulator >= dt) {
			sim();
			accumulator -= dt;
		}
	}
	else {
		accumulator = 0.0f;
	}

	inputManager.endFrame();

}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (action == GLFW_REPEAT && !inputManager.getTextEdit()) return;
	bool down = action != GLFW_RELEASE;

	switch (key) {
		case GLFW_KEY_ESCAPE: inputManager.setKeyDown(27, down); return;
		case GLFW_KEY_ENTER: inputManager.setKeyDown(13, down); return;
		case GLFW_KEY_BACKSPACE: inputManager.setKeyDown(8, down); return;
		case GLFW_KEY_DELETE: inputManager.setKeyDown(127, down); return;
	}

	if (key >= 32 && key < 128) {
		if (!inputManager.getTextEdit())
			inputManager.setKeyDown((unsigned char)std::tolower(key), down);
		return;
	}

	inputManager.setSpecialKeyDown(key, down);
}

void charCallback(GLFWwindow* window, unsigned int codepoint) {
	if (inputManager.getTextEdit() && codepoint < 128)
		inputManager.setKeyDown((unsigned char)codepoint, true);
}

void cursorPosCallback(GLFWwindow* window, double x, double y) {
	int winW, winH;
	glfwGetWindowSize(window, &winW, &winH);
	if (winW == 0 || winH == 0) return;

	inputManager.setMousePosition(
		(int)(x * gWindowWidth / winW),
		gWindowHeight - (int)(y * gWindowHeight / winH));
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
	inputManager.setMouseButton(button, action == GLFW_PRESS);
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);

	glfwSetErrorCallback([](int error, const char* desc) {
		std::cerr << "GLFW Error " << error << ": " << desc << "\n";
	});

	if (!glfwInit()) {
		std::cerr << "Failed to init GLFW\n";
		return 1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

	GLFWwindow* window = glfwCreateWindow(WIN_W, WIN_H, "My Engine", nullptr, nullptr);
	if (!window) {
		std::cerr << "Failed to create window\n";
		glfwTerminate();
		return 1;
	}

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	if (!gladLoadGL(glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD\n";
		return 1;
	}

	glfwSetKeyCallback(window, keyCallback);
	glfwSetCharCallback(window, charCallback);
	glfwSetCursorPosCallback(window, cursorPosCallback);
	glfwSetMouseButtonCallback(window, mouseButtonCallback);

	glfwGetFramebufferSize(window, &gWindowWidth, &gWindowHeight);

	init();

	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();

		int width, height;
		glfwGetFramebufferSize(window, &width, &height);
		reshape(width, height);

		timer(0);
		display();

		glfwSwapBuffers(window);
	}

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}

#include <GL/glut.h>
#include <GL/freeglut.h>
#include <FreeImage.h>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Engine/GameObject.h"
#include "Components/TransformComponent.h"
#include "Engine/Scene.h"


using namespace std;


GameObject::GameObject(Scene& scene) : scene(scene) {
	repeatX = 64.0f;
	repeatY = 64.0f;

	//create a transform
	ComponentID transformID = addNewComponent<TransformComponent>();
	transform = getComponent<TransformComponent>();

	isSolid = false;
}


vector<ComponentID>& GameObject::getAllComponents() {
	return components;
}




void GameObject::addChild(ObjectID childID) {
	childrenIDs.push_back(childID);
}






#include <GL/glut.h>
#include <GL/freeglut.h>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Engine/GameObject.h"
#include "Components/TransformComponent.h"
#include "Engine/Scene.h"


using namespace std;


GameObject::GameObject(TransformComponent& transform) : transform(transform) {
}


vector<ComponentID>& GameObject::getAllComponents() {
	return components;
}


void GameObject::addChild(ObjectID childID) {
	childrenIDs.push_back(childID);
}






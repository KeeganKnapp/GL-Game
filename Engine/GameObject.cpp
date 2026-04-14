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

using namespace std;


GameObject::GameObject(Registry<Component, ComponentID>& componentRegistry) : componentRegistry(componentRegistry) {
	repeatX = 64.0f;
	repeatY = 64.0f;

	//create a transform
	auto transformPtr = std::make_unique<TransformComponent>();
	ComponentID transformID = addComponent(std::move(transformPtr));
	transform = getComponent<TransformComponent>();

	isSolid = false;
}




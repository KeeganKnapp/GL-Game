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
	/*
	//x = y = z = 0;
	sizeX = sizeY = 1;
	colorR = colorG = colorB = 1;
	mass = 1.0f;

	vx = vy = 0.0f;
	ax = ay = 0.0f;
	fx = fy = 0.0f;
	*/


	repeatX = 64.0f;
	repeatY = 64.0f;


	auto transformPtr = std::make_unique<TransformComponent>();
	ComponentID transformID = addComponent(std::move(transformPtr));
	transform = getComponent<TransformComponent>();


/*
	isSolid = false;
	destroyed = false;
	gravity = false;
	grounded = false;
	character = nullptr;
	texID = -1;
*/

}

void GameObject::drawGameObject(GameObject* parameters)
{
	//glPushMatrix();
	//glTranslatef(parameters->x, parameters->y, parameters->z);
	glEnable(GL_TEXTURE_2D);


	if(character != nullptr) {
		if (!parameters->destroyed) {
			character->drawCharacter();
		}
	}
	else if(texID != -1) {
		glPushMatrix();
		glTranslatef(transform->pos.x, transform->pos.y, 0.0f);

		glBindTexture(GL_TEXTURE_2D, texID);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		float tileW = 64.0f;
		float tileH = 64.0f;

		float u = transform->scale.x / tileW;
		float v = transform->scale.y / tileH;

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(-transform->scale.x/2, -transform->scale.y/2);
		glTexCoord2f(u,    0.0f); glVertex2f( transform->scale.x/2, -transform->scale.y/2);
		glTexCoord2f(u,    v);    glVertex2f( transform->scale.x/2,  transform->scale.y/2);
		glTexCoord2f(0.0f, v);    glVertex2f(-transform->scale.x/2,  transform->scale.y/2);
		glEnd();

		glPopMatrix();
	}

	else {
		glPushMatrix();
		glTranslatef(parameters->x, parameters->y, parameters->z);

		if (!parameters->destroyed)
		{

			cout << "Drawing shape for game object" << endl;

			glColor3f(parameters->colorR, parameters->colorG, parameters->colorB);

			glDisable(GL_TEXTURE_2D);
			glBegin(GL_POLYGON);
			glVertex3f(-transform->scale.x / 2, -transform->scale.y /2, 0);
			glVertex3f(transform->scale.x / 2, -transform->scale.y /2, 0);
			glVertex3f(transform->scale.x / 2, transform->scale.y /2, 0);
			glVertex3f(-transform->scale.x / 2, transform->scale.y /2, 0);
			glEnd();
			glEnable(GL_TEXTURE_2D);


		}

		glDisable(GL_TEXTURE_2D);
		glPopMatrix();

	}



}

/*
void GameObject::moveGameObject(float dx, float dy, vector<GameObject*> wo) {
	float cx = transform->pos.x + dx;
	float cy = transform->pos.y + dy;
	GameObject* hit = nullptr;

	for (auto* gobj : wo) {
		if (gobj == this) continue;

		if (checkCollision(gobj, cx, cy)) {
			hit = gobj;
			break;
		}
	}

	if (hit == nullptr) {
		transform->pos.x = cx;
		transform->pos.y = cy;
	}
	else {
		// X-only movement
		if (dx != 0.0f && dy == 0.0f) {
			if (dx > 0) {
				transform->pos.x = hit->transform->pos.x - hit->transform->scale.x / 2.0f - transform->scale.x / 2.0f;
			} else if (dx < 0) {
				transform->pos.x = hit->transform->pos.x + hit->transform->scale.x/ 2.0f + transform->scale.y / 2.0f;
			}
			vx = 0.0f;
		}

		// Y-only movement
		if (dy != 0.0f && dx == 0.0f) {
			if (dy > 0) { // falling
				transform->pos.y = hit->transform->pos.y - hit->transform->scale.y / 2.0f - transform->scale.y / 2.0f;
				grounded = true;
			} else if (dy < 0) { // ceiling
				transform->pos.y = hit->transform->pos.y + hit->transform->scale.y / 2.0f + transform->scale.y / 2.0f;
			}
			vy = 0.0f;
		}
	}

	if (character != nullptr)
		character->moveCharacter(transform->pos.x, transform->pos.y);
}
*/

void GameObject::drawHitBox() {
		if(!destroyed) {
			glPushMatrix();

			glTranslatef(transform->pos.x, transform->pos.y, z);

			glDisable(GL_TEXTURE_2D);

			glColor3f(0.0f, 1.0f, 0.0f);
			glLineWidth(30);

			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

			glBegin(GL_POLYGON);
			glVertex3f(-transform->scale.x / 2, -transform->scale.y /2, 0);
			glVertex3f(transform->scale.x / 2, -transform->scale.y /2, 0);
			glVertex3f(transform->scale.x / 2, transform->scale.y /2, 0);
			glVertex3f(-transform->scale.x / 2, transform->scale.y /2, 0);
			glEnd();

			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			glEnable(GL_TEXTURE_2D);

			glPopMatrix();
		}
	}

/*
void GameObject::updateGameObject(float dt, vector<GameObject*> wo) {
	grounded = false;

	//acceleration
	ax = fx/mass;
	ay = fy/mass;

	//changes velocity over time
	vx += ax * dt;
	vy += ay * dt;

	//changes position over time
	float dx = vx * dt;
	float dy = vy * dt;

	moveGameObject(dx, 0, wo); 	//move game objects by original physics variables
	moveGameObject(0, dy, wo);
	


	if(!grounded) {
		grounded = checkGrounded(wo);
	}

	fx = 0.0f;
	fy = 0.0f;
}
*/

void GameObject::applyForce(float forceX, float forceY) {
	fx += forceX;
	fy += forceY;
}

bool GameObject::checkGrounded(vector<GameObject*> wo) {
	float eps = 0.05f;

	float testX = transform->pos.x;
	float testY = transform->pos.y + eps;

	for (auto* gobj : wo) {
		if (gobj == this) continue;

		if (checkCollision(gobj, testX, testY)) {
			return true;
		}
	}
	return false;

}
bool GameObject::checkCollision(GameObject* other, float cx, float cy) // AABB - AABB collision
{
	float leftA   = cx - transform->scale.x / 2.0f;
	float rightA  = cx + transform->scale.x / 2.0f;
	float topA    = cy - transform->scale.y / 2.0f;
	float bottomA = cy + transform->scale.y / 2.0f;

	float leftB   = other->transform->pos.x - other->transform->scale.x / 2.0f;
	float rightB  = other->transform->pos.x + other->transform->scale.x / 2.0f;
	float topB    = other->transform->pos.y - other->transform->scale.y / 2.0f;
	float bottomB = other->transform->pos.y + other->transform->scale.y / 2.0f;


	if (
		rightA > leftB &&
		leftA  < rightB &&
		bottomA > topB &&
		topA    < bottomB) 
	{
		if(other->isSolid)
			return true;
		else
			return false;
	}
	else
		return false;




	/*
		if(rightA >= leftB && leftA <= rightB && bottomA >= topB && topA <= bottomB) {
			return true;
		}
	*/
}




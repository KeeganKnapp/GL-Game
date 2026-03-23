#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <vector>
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "gameobject.h"

using namespace std;


GameObject::GameObject() {
	x = y = z = 0;
	sizeX = sizeY = 1;
	colorR = colorG = colorB = 1;
	mass = 1.0f;

	vx = vy = 0.0f;
	ax = ay = 0.0f;
	fx = fy = 0.0f;

	repeatX = 64.0f;
	repeatY = 64.0f;

	isSolid = false;
	destroyed = false;
	gravity = false;
	grounded = false;
	isCollectible = false;
	character = nullptr;
	texID = -1;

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
		glTranslatef(parameters->x, parameters->y, parameters->z);

		glBindTexture(GL_TEXTURE_2D, texID);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		float tileW = 64.0f;
		float tileH = 64.0f;

		float u = sizeX / tileW;
		float v = sizeY / tileH;

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(-sizeX/2, -sizeY/2);
		glTexCoord2f(u,    0.0f); glVertex2f( sizeX/2, -sizeY/2);
		glTexCoord2f(u,    v);    glVertex2f( sizeX/2,  sizeY/2);
		glTexCoord2f(0.0f, v);    glVertex2f(-sizeX/2,  sizeY/2);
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
			glVertex3f(-sizeX / 2, -sizeY /2, 0);
			glVertex3f(sizeX / 2, -sizeY /2, 0);
			glVertex3f(sizeX / 2, sizeY /2, 0);
			glVertex3f(-sizeX / 2, sizeY /2, 0);
			glEnd();
			glEnable(GL_TEXTURE_2D);
				

		}

		glDisable(GL_TEXTURE_2D);
		glPopMatrix();

	}



}



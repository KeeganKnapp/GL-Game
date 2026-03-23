#include "character.h"
#pragma once


class GameObject
{
public:
	// object state
	GLfloat   x, y, z, sizeX, sizeY;
	GLfloat   colorR, colorG, colorB;
	GLfloat   mass;
	float vx, vy;
	float ax, ay;
	float fx, fy;
	bool      isSolid;
	bool      destroyed;
	bool      gravity;
	bool	  grounded;


	bool	  isCollectible = false;
	bool	  isFinish = false;
	bool	  win = false;

	float repeatX;
	float repeatY;

	int collectiblesCount;

	Character* character;
	GLuint texID;

	GameObject();
	
	void drawGameObject(GameObject*);
	void drawHitBox() {
		if(!destroyed) {
			glPushMatrix();

			glTranslatef(x, y, z);

			glDisable(GL_TEXTURE_2D);

			glColor3f(0.0f, 1.0f, 0.0f);
			glLineWidth(30);

			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

			glBegin(GL_POLYGON);
			glVertex3f(-sizeX / 2, -sizeY /2, 0);
			glVertex3f(sizeX / 2, -sizeY /2, 0);
			glVertex3f(sizeX / 2, sizeY /2, 0);
			glVertex3f(-sizeX / 2, sizeY /2, 0);
			glEnd();

			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			glEnable(GL_TEXTURE_2D);

			glPopMatrix();
		}
	}
	void moveGameObject(float dx, float dy, vector<GameObject*> wo) {
		float cx = x + dx;
		float cy = y + dy;
		GameObject* hit = nullptr;

		for (auto* gobj : wo) {
			if (gobj == this) continue;

			if (checkCollision(gobj, cx, cy)) {
				hit = gobj;
				break;
			}
		}

		if (hit == nullptr) {
			x = cx;
			y = cy;
		}
		else {
			// X-only movement
			if (dx != 0.0f && dy == 0.0f) {
				if (dx > 0) {
					x = hit->x - hit->sizeX / 2.0f - sizeX / 2.0f;
				} else if (dx < 0) {
					x = hit->x + hit->sizeX / 2.0f + sizeX / 2.0f;
				}
				vx = 0.0f;
			}

			// Y-only movement
			if (dy != 0.0f && dx == 0.0f) {
				if (dy > 0) { // falling
					y = hit->y - hit->sizeY / 2.0f - sizeY / 2.0f;
					grounded = true;
				} else if (dy < 0) { // ceiling
					y = hit->y + hit->sizeY / 2.0f + sizeY / 2.0f;
				}
				vy = 0.0f;
			}
		}

		if (character != nullptr)
			character->moveCharacter(x, y);
	}
	void updateGameObject(float dt, vector<GameObject*> wo) {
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

		moveGameObject(dx, 0, wo);
		moveGameObject(0, dy, wo);

		if(!grounded) {
			grounded = checkGrounded(wo);
		}

		fx = 0.0f;
		fy = 0.0f;
	}

	void applyForce(float forceX, float forceY) {
		fx += forceX;
		fy += forceY;
	}

	bool checkGrounded(vector<GameObject*> wo) {
		float eps = 0.05f;

		float testX = x;
		float testY = y + eps;

		for (auto* gobj : wo) {
			if (gobj == this) continue;

			if (checkCollision(gobj, testX, testY)) {
				return true;
			}
		}
		return false;

	}
	bool checkCollision(GameObject* other, float cx, float cy) // AABB - AABB collision
	{
		float leftA   = cx - sizeX / 2.0f;
		float rightA  = cx + sizeX / 2.0f;
		float topA    = cy - sizeY / 2.0f;
		float bottomA = cy + sizeY / 2.0f;

		float leftB   = other->x - other->sizeX / 2.0f;
		float rightB  = other->x + other->sizeX / 2.0f;
		float topB    = other->y - other->sizeY / 2.0f;
		float bottomB = other->y + other->sizeY / 2.0f;
		

		if (
		rightA > leftB &&
		leftA  < rightB &&
		bottomA > topB &&
		topA    < bottomB) 
		{
			if(other->isCollectible) {
				if(!other->destroyed)
					collectiblesCount++;
				other->destroyed = true;
			}
			if(other->isFinish) {
				win = true;
			}
			if(other->isSolid) {
				return true;
			}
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
};


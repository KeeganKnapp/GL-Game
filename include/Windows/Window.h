#pragma once
#include <glm/ext/vector_float2.hpp>
#include <GL/glut.h>
#include <tuple>
#include <GL/freeglut.h>
#include <vector>
#include "ui.h"





class Window {
public:
	Rect bounds;
	Rect pixelBounds;
	glm::vec2 mouse;
	float aspect;

	virtual ~Window() = default;

	Window(const Rect& bounds, string name) : bounds(bounds), container(name, {{0.0f,0.0f},{1.0f,1.0f}})
	{}

	virtual void start() {}

	virtual void update(float dt, glm::vec2 mouse) {
		this->mouse = mouse;
	}

	virtual void onClick(std::tuple<glm::vec2, int, int> mouseClick) {

	}

	virtual void addUIElement(UIElementID id) {
		container.addElement(id);
	}

	void clearUIElements() {
		container.elements.clear();
	}

	virtual bool checkHover(glm::vec2 mouse) const {
		return mouse.x >= pixelBounds.pos.x &&
		mouse.x <= pixelBounds.pos.x + pixelBounds.scale.x &&
		mouse.y >= pixelBounds.pos.y &&
		mouse.y <= pixelBounds.pos.y + pixelBounds.scale.y;
	}

	virtual void render(glm::vec2 screenDim) {
		pixelBounds = getPixelBounds(screenDim.x, screenDim.y);

		int px = (int)pixelBounds.pos.x;
		int py = (int)pixelBounds.pos.y;
		int pw = (int)pixelBounds.scale.x;
		int ph = (int)pixelBounds.scale.y;

		glViewport(px, py, pw, ph);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		glDisable(GL_TEXTURE_2D);

		aspect = (float)pw / ph;

		glColor3f(0.0f, 0.0f, 0.0f);
		glLineWidth(5.0f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();


		glEnable(GL_TEXTURE_2D);
	}

	Rect getPixelBounds(int screenWidth, int screenHeight) const {
		glm::vec2 pos{bounds.pos.x * screenWidth, bounds.pos.y * screenHeight};
		glm::vec2 scale{bounds.scale.x * screenWidth, bounds.scale.y * screenHeight};
		return {
		     pos,
		     scale
		};
	}
protected:
	UIContainer container;
};

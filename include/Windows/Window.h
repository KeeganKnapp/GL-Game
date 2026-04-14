#pragma once
#include <glm/ext/vector_float2.hpp>
#include <GL/glut.h>
#include <tuple>
#include <GL/freeglut.h>
#include <vector>
#include "ui.h"

#include <string>





class Window {
public:
	Rect bounds;
	Rect pixelBounds;
	glm::vec2 mouse;
	float aspect;

	virtual ~Window() = default;

	Window(const Rect& bounds, std::string name);



	virtual void start() {}

	virtual void update(float dt, glm::vec2 mouse);

	virtual void onClick(std::tuple<glm::vec2, int, int> mouseClick);

	virtual void addUIElement(UIElementID id);

	void clearUIElements();

	virtual bool checkHover(glm::vec2 mouse) const;

	virtual void render(glm::vec2 screenDim);

	Rect getPixelBounds(int screenWidth, int screenHeight) const;
protected:
	UIContainer container;
};

#pragma once
#include <glm/ext/vector_float2.hpp>
#include <GL/glut.h>
#include <tuple>
#include <GL/freeglut.h>
#include <vector>
#include "ui.h"

#include <string>

class InputManager;

using clickUIHandler = std::function<void(UIElementID)>;

class Window {
public:
	UIElementID containerID;
	Rect bounds;
	Rect pixelBounds;
	float aspect;

	virtual ~Window() = default;

	Window(const Rect& bounds, std::string name);


	virtual void start() {}

	virtual void update(float dt, InputManager&);
	

	virtual void UIClickHandler(UIElementID elID);

	void subscribeToClickUI(clickUIHandler);

	virtual void onClick(InputManager&);

	virtual void addUIElement(UIElementID id);

	void clearUIElements();

	bool checkHover(InputManager&) const;

	virtual void render(glm::vec2 screenDim);

	Rect getPixelBounds(int screenWidth, int screenHeight) const;
protected:
	UIContainer* container;
	std::vector<clickUIHandler> clickUIHandlers;

	void notifyClickUI(UIElementID elID);
};

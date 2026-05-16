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
	UIElementID containerID = 0;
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


	void setHorizontalLayout();

	void clearUIElements();

	bool checkHover(InputManager&) const;

	virtual void render(glm::vec2 screenDim);

	Rect getPixelBounds(int screenWidth, int screenHeight) const;
protected:
	UIElementID container;
	std::vector<clickUIHandler> clickUIHandlers;
	std::vector<UIElementID> uiToClear;

	void notifyClickUI(UIElementID elID);
};

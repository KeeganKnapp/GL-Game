#pragma once
#include "Windows/Window.h"
#include "registry.h"

#include <glm/ext/vector_float2.hpp>
#include <tuple>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <string>
#include <vector>

class ResourcesWindow;
class RenderEngine;

class GameWindow : public Window {
	public:
		RenderEngine* renderEngine;
		GameObject* selectedObject = nullptr;
		std::vector<UIElementID> widgets;

		ObjectID testObject = 0;

	GameWindow(const Rect& bounds, std::string name, RenderEngine* renderEngine );

	void addUIElement(UIElementID id) override;

	void onClick(std::tuple<glm::vec2, int, int> mouseClick, ResourcesWindow* resourcesWindow, PrefabID id, Scene& scene);

	void update(float dt, glm::vec2 mouse) override;

	glm::vec2 getLocalPos(glm::vec2 mouse);

    	void render(glm::vec2 screenDim) override;





};

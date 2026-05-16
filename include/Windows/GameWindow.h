#pragma once
#include "Windows/Window.h"
#include "registry.h"

#include <glm/ext/vector_float2.hpp>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <string>
#include <vector>

class ResourcesWindow;
class RenderEngine;
class Scene;
class InputManager;

class GameWindow : public Window {
	public:
		std::optional<PrefabID> queuedPrefabForLoad;
		RenderEngine* renderEngine;
		Scene& scene;
		ObjectID selectedObjectID = 0;
		ObjectID dragObjectID = 0;
		std::vector<UIElementID> widgets;

		ObjectID testObject = 0;


	void UIClickHandler(UIElementID elID) override;

	GameWindow(const Rect& bounds, std::string name, RenderEngine* renderEngine, Scene& scene);

	void addUIElement(UIElementID id) override;

	void onClick(InputManager&, Registry<GameObjectPrefab, PrefabID>& prefabs);

	void onClick(InputManager&) override;

	void update(float dt, InputManager&) override;

	glm::vec2 getLocalPos(InputManager&);

    	void render(glm::vec2 screenDim) override;





};

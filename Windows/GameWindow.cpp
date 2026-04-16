#include "Windows/GameWindow.h"
#include "Components/TransformComponent.h"
#include "Components/CameraComponent.h"
#include "Rendering/RenderEngine.h"
#include "Windows/ResourcesWindow.h"
#include "ui.h"
#include <iostream>
#include <string>
#include "Input/InputManager.h"


GameWindow::GameWindow(const Rect& bounds, std::string name, RenderEngine* renderEngine, Scene& scene):
	Window(bounds, name), renderEngine(renderEngine), scene(scene)
{}


void GameWindow::addUIElement(UIElementID id)  {
	widgets.push_back(id);
}

//for when played
 void GameWindow::onClick(InputManager& inputManager) {

	if(!checkHover(inputManager)) return;

	std::cout << "clicking inside game window" << std::endl;
	for(UIElementID id : widgets) {
		UIElement* el = UIFactory::getUIElement(id);
		el->onClick(inputManager, containerID);
	}

}

//for when paused
void GameWindow::onClick(InputManager& inputManager, Registry<GameObjectPrefab, PrefabID>& prefabs) {
	if(!checkHover(inputManager)) return;

	for(UIElementID id : widgets) {
		UIElement* el = UIFactory::getUIElement(id);
		el->onClick(inputManager, containerID);
	}
	
	glm::vec2 world = getLocalPos(inputManager);



	if (inputManager.wasMouseButtonDown(GLUT_LEFT_BUTTON)) {
		std::cout << "Click! " << std::endl;
		glm::vec2 world = getLocalPos(inputManager);

		if(queuedPrefabForLoad) {
			GameObjectPrefab* prefab = prefabs.tryGet(*queuedPrefabForLoad);
			if(prefab) {
				ObjectID objID = scene.loadGameObjectFromPrefab(prefab, world);
				UIElementID elID = CreateUIForHierarchy(objID);
				notifyClickUI(elID);
				queuedPrefabForLoad = {};
			}
		}
		//select game object at position
		else {
			selectedObject = scene.getGameObjectAt(world);
		}
	}		

	if(inputManager.wasMouseButtonReleased(GLUT_LEFT_BUTTON)) {
		selectedObject = nullptr;
	}
}


void GameWindow::update(float dt, InputManager& inputManager)  {

	if(!checkHover(inputManager)) return;

	if(selectedObject && inputManager.isMouseButtonDown(GLUT_LEFT_BUTTON)) {
		selectedObject->transform->pos = getLocalPos(inputManager);
	}
}


UIElementID GameWindow::CreateUIForHierarchy(ObjectID id) {
	GameObject* gobj = scene.getGameObject(id);

	UIDefinition uidef = {
		UIElementType::ValueButton,
		gobj->name,
		id
	};

	return UIFactory::createUIFromDefinition(uidef);

}


void GameWindow::UIClickHandler(UIElementID elID) {
	if(UIPrefab* prefab = dynamic_cast<UIPrefab*>(UIFactory::getUIElement(elID))) {
		queuedPrefabForLoad = prefab->prefabID;
	}

}


glm::vec2 GameWindow::getLocalPos(InputManager& inputManager) {
	glm::vec2 mouse = {inputManager.mouseX, inputManager.mouseY};


	glm::vec2 localPos = mouse - pixelBounds.pos;
	glm::vec2 normalizedPos = localPos / pixelBounds.scale;
	glm::vec2 halfDims(aspect*1000.0f, 1000.0f);
	glm::vec2 view(-halfDims.x + normalizedPos.x * (2.0f * halfDims.x),
		halfDims.y - normalizedPos.y * (2.0f * halfDims.y));


	CameraComponent* camera;
	camera = renderEngine->paused ? renderEngine->pausedCamera : renderEngine->camera;


	glm::vec2 world;
	if(camera)
		world = view + camera->pos;
	else
		std::cout << "render engine camera not initialized" << std::endl;

	return world;
}



void GameWindow::render(glm::vec2 screenDim)  {
	Window::render(screenDim);		

	if(renderEngine != nullptr)
		renderEngine->render(aspect);

	for (UIElementID id : widgets) {
		UIElement* el = UIFactory::getUIElement(id);

		el->setPixelBoundsFromParent(pixelBounds);
		el->render();
	}

	/*
		glColor3f(1.0f, 0.0f, 0.0f);
		glBegin(GL_QUADS);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();
	*/


	//renderEngine.render(aspect);
}




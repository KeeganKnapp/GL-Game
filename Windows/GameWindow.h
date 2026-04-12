#include "Windows/Window.h"
#include "Components/CameraComponent.h"
#include "Rendering/RenderEngine.h"
#include "Engine/PhysicsEngine.h"
#include "registry.h"

#include <glm/ext/vector_float2.hpp>
#include <tuple>
#include <GL/glut.h>
#include <GL/freeglut.h>


class GameWindow : public Window {
	public:
		RenderEngine* renderEngine;
		PhysicsEngine& physicsEngine;
		GameObject* selectedObject = nullptr;
		vector<UIElementID> widgets;

		ObjectID testObject = 0;

		GameWindow(const Rect& bounds, string name, RenderEngine* renderEngine, PhysicsEngine& physicsEngine ):
			Window(bounds, name), renderEngine(renderEngine), physicsEngine(physicsEngine)

		{}


	void addUIElement(UIElementID id) override {
		widgets.push_back(id);
	}

	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {

		for(UIElementID id : widgets) {
			UIElement* el = UIFactory::getUIElement(id);
			el->onClick(mouseClick);
		}


		glm::vec2 pos = std::get<0>(mouseClick);
		int button = std::get<1>(mouseClick);
		int state = std::get<2>(mouseClick);
		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
			cout << "Click! " << endl;
			testClickRender(pos);
		}		

		else if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) {
			selectedObject = nullptr;
		}
	}


	void update(float dt, glm::vec2 mouse) override {
		Window::update(dt, mouse);

		if(selectedObject) {
			selectedObject->transform->pos = getLocalPos(mouse);
		}
	}

	void testClickRender(glm::vec2 mouse) {
		glm::vec2 world = getLocalPos(mouse);
		selectedObject = physicsEngine.getGameObjectAt(world);
		cout << world.x << " " << world.y << endl;
		if(selectedObject != nullptr)
			cout << "Found! " << selectedObject->name << endl;

		//physicsEngine.getGameObject(testObject)->transform->pos = world;

	}


	glm::vec2 getLocalPos(glm::vec2 mouse) {
		glm::vec2 localPos = mouse - pixelBounds.pos;
		glm::vec2 normalizedPos = localPos / pixelBounds.scale;
		glm::vec2 halfDims(aspect*1000.0f, 1000.0f);
		glm::vec2 view(-halfDims.x + normalizedPos.x * (2.0f * halfDims.x),
		 		halfDims.y - normalizedPos.y * (2.0f * halfDims.y));

		glm::vec2 world;
		if(renderEngine->camera)
			world = view + renderEngine->camera->pos;
		else
			cout << "render engine camera not initialized" << endl;

		glm::vec2 screenDrawPos = world - renderEngine->camera->pos;
		//return screenDrawPos;
		return world;
	}

/*
	GameObject* getClick(std::tuple<glm::vec2, int, int> mouseClick) {
		glm::vec2 pos = std::get<0>(mouseClick);
		if(!checkHover(pos)) return nullptr;

		if(button == G
		for(GameObject* obj : worldObjects) {
			if(obj->checkHover(pos)) {

			}
		}
	}
*/

    	void render(glm::vec2 screenDim) override {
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





};

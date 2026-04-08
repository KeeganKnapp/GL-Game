#include "Windows/Window.h"
#include "Components/CameraComponent.h"
#include "Rendering/RenderEngine.h"
#include "registry.h"

#include <glm/ext/vector_float2.hpp>
#include <tuple>
#include <GL/glut.h>
#include <GL/freeglut.h>


class GameWindow : public Window {
	public:
		RenderEngine* renderEngine;

		GameWindow(const Rect& bounds, vector<GameObject*>& worldObjects, RenderEngine* renderEngine):
			Window(bounds), renderEngine(renderEngine)
		{}

/*
	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		glm::vec2 pos = std::get<0>(mouseClick);
		int button = std::get<1>(mouseClick);
		int state = std::get<2>(mouseClick);
		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
			toggled = !toggled;
			onToggleCallback(toggled);
		}		
	}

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

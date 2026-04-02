#include "Windows/Window.h"
#include "Components/CameraComponent.h"
#include <glm/ext/vector_float2.hpp>
#include "Rendering/RenderEngine.h"
#include <GL/glut.h>
#include <GL/freeglut.h>


class GameWindow : public Window {
	public:
		RenderEngine* renderEngine;

		GameWindow(const Rect& bounds, vector<GameObject*>& worldObjects, RenderEngine* renderEngine):
			Window(bounds), renderEngine(renderEngine)
		{}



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

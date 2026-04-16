#include "Windows/EditorWindow.h"
#include <string>



EditorWindow::EditorWindow(const Rect& bounds, std::string name) : 
	Window(bounds, name)
{}

void EditorWindow::update(float dt, InputManager& inputManager)  {
	container->update(inputManager);
} 

void EditorWindow::onClick(InputManager& inputManager)  {
	if(!checkHover(inputManager)) return;

	auto elID = container->onClick(inputManager, containerID);
	if(elID)
		notifyClickUI(*elID);	
}

void EditorWindow::UIClickHandler(UIElementID elID) {
	container->addElement(elID);
}


void EditorWindow::render(glm::vec2 screenDim)  {
	Window::render(screenDim);

	container->setPixelBoundsFromParent(pixelBounds);
	container->render();
}

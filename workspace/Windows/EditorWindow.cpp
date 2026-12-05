#include "Windows/EditorWindow.h"
#include <string>



EditorWindow::EditorWindow(const Rect& bounds, std::string name) : 
	Window(bounds, name)
{}

void EditorWindow::update(float dt, InputManager& inputManager)  {
	UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));

	if(!checkHover(inputManager) || !container) return;
	container->update(inputManager);
} 

void EditorWindow::onClick(InputManager& inputManager)  {
	//if(!checkHover(inputManager)) return;
	
	UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));
	if(!container) return;

	auto elID = container->onClick(inputManager, containerID);
	if(elID)
		notifyClickUI(*elID);	
}

void EditorWindow::UIClickHandler(UIElementID elID) {
	UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));
	if(!container) return;

	container->addElement(elID);
}


void EditorWindow::render(glm::vec2 screenDim)  {
	UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));
	if(!container) return;

	Window::render(screenDim);

	container->setPixelBoundsFromParent(pixelBounds);
	container->render();
}

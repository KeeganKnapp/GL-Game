#include "Windows/EditorWindow.h"
#include <string>



EditorWindow::EditorWindow(const Rect& bounds, std::string name) : 
	Window(bounds, name)
{}

void EditorWindow::update(float dt, glm::vec2 mouse)  {
	container.update(mouse);
} 

void EditorWindow::onClick(std::tuple<glm::vec2, int, int> mouseClick)  {
	container.onClick(mouseClick);
}

void EditorWindow::render(glm::vec2 screenDim)  {
	Window::render(screenDim);

	container.setPixelBoundsFromParent(pixelBounds);
	container.render();
}

#include "Windows/Window.h"
#include <string>
#include "Input/InputManager.h"


Window::Window(const Rect& bounds, std::string name) : bounds(bounds)
{
	containerID = UIFactory::instance().createUIFromDefinition(
	{
		UIElementType::Container,
		name,
	});
}


void Window::update(float dt, InputManager& inputManager) {}


void Window::UIClickHandler(UIElementID elID) {}

void Window::subscribeToClickUI(clickUIHandler handler) {
	clickUIHandlers.push_back(std::move(handler));
}


 void Window::onClick(InputManager& inputManager) {

}

void Window::setHorizontalLayout() {
	UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));
	
	if(!container) return;

	container->setHorizontalLayout();
}


bool Window::checkHover(InputManager& inputManager) const {
	int px = inputManager.mouseX;
	int py = inputManager.mouseY;

	return px >= pixelBounds.pos.x &&
	px <= pixelBounds.pos.x + pixelBounds.scale.x &&
	py >= pixelBounds.pos.y &&
	py <= pixelBounds.pos.y + pixelBounds.scale.y;
}

 void Window::addUIElement(UIElementID id) {

	UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));


	if(!container) return;
	container->addElement(id);
}

void Window::clearUIElements() {

	UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));

	if (!container) return;

	auto elementsCopy = container->elements;
	container->elements.clear(); // detach first

	for (UIElementID id : elementsCopy) {
		//UIFactory::queueForRemoval(id);
	}

}


void Window::render(glm::vec2 screenDim) {
	UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));

	if(!container) return;

	pixelBounds = getPixelBounds(screenDim.x, screenDim.y);
	container->relayout(pixelBounds);

	int px = (int)pixelBounds.pos.x;
	int py = (int)pixelBounds.pos.y;
	int pw = (int)pixelBounds.scale.x;
	int ph = (int)pixelBounds.scale.y;

	glViewport(px, py, pw, ph);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glDisable(GL_TEXTURE_2D);

	aspect = (float)pw / ph;

	glColor3f(0.0f, 0.0f, 0.0f);
	glLineWidth(5.0f);
	glBegin(GL_LINE_LOOP);
	glVertex2f(-1.0f, -1.0f);
	glVertex2f( 1.0f, -1.0f);
	glVertex2f( 1.0f,  1.0f);
	glVertex2f(-1.0f,  1.0f);
	glEnd();


	glEnable(GL_TEXTURE_2D);
}

Rect Window::getPixelBounds(int screenWidth, int screenHeight) const {
	glm::vec2 pos{bounds.pos.x * screenWidth, bounds.pos.y * screenHeight};
	glm::vec2 scale{bounds.scale.x * screenWidth, bounds.scale.y * screenHeight};
	return {
		pos,
		scale
	};
}


void Window::notifyClickUI(UIElementID elID) {
	for(auto& handler : clickUIHandlers) {
		if(handler) {
			handler(elID);
		}

	}

}




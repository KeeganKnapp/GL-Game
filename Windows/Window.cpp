#include "Windows/Window.h"
#include <string>


Window::Window(const Rect& bounds, std::string name) : bounds(bounds), container(name, {{0.0f,0.0f},{1.0f,1.0f}})
{}


void Window::update(float dt, glm::vec2 mouse) {
	this->mouse = mouse;
}

 void Window::onClick(std::tuple<glm::vec2, int, int> mouseClick) {

}

 void Window::addUIElement(UIElementID id) {
	container.addElement(id);
}

void Window::clearUIElements() {
	container.elements.clear();
}

 bool Window::checkHover(glm::vec2 mouse) const {
	return mouse.x >= pixelBounds.pos.x &&
	mouse.x <= pixelBounds.pos.x + pixelBounds.scale.x &&
	mouse.y >= pixelBounds.pos.y &&
	mouse.y <= pixelBounds.pos.y + pixelBounds.scale.y;
}

void Window::render(glm::vec2 screenDim) {
	pixelBounds = getPixelBounds(screenDim.x, screenDim.y);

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

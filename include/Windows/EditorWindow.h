#include "Window.h"
#include <tuple>
#include "ui.h"
#pragma once

class EditorWindow : public Window {
	public:

		EditorWindow(const Rect& bounds, string name) : 
			Window(bounds, name)
		{}

		void update(float dt, glm::vec2 mouse) override {
			container.update(mouse);
		} 

		void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
			container.onClick(mouseClick);
		}

		void render(glm::vec2 screenDim) override {
			Window::render(screenDim);

			container.setPixelBoundsFromParent(pixelBounds);
			container.render();
		}
};

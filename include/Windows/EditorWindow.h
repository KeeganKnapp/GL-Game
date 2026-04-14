#include "Window.h"
#include <tuple>
#include <string>
#include "ui.h"
#pragma once

class EditorWindow : public Window {
	public:
		EditorWindow(const Rect& bounds, std::string name);

		void update(float dt, glm::vec2 mouse) override;

		void onClick(std::tuple<glm::vec2, int, int> mouseClick) override;

		void render(glm::vec2 screenDim) override;
};

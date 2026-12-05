#include "Window.h"
#include <tuple>
#include <string>
#include "ui.h"
#pragma once

class EditorWindow : public Window {
	public:
		EditorWindow(const Rect& bounds, std::string name);

		void update(float dt, InputManager&) override;

		void onClick(InputManager&) override;

		void UIClickHandler(UIElementID elID) override;

		void render(glm::vec2 screenDim) override;
};

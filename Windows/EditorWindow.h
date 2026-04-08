#include "Window.h"
#include <tuple>
#include "ui.h"


class EditorWindow : public Window {
	public:
		vector<UIContainer*> containers;

		EditorWindow(const Rect& bounds) : 
			Window(bounds)
		{}

		void update(float dt, glm::vec2 mouse) override {
			for(UIContainer* uic : containers) {
				uic->update(mouse);
			}
		} 

		void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
			for(UIContainer* uic : containers) {
				uic->onClick(mouseClick);
			}

		}

		void render(glm::vec2 screenDim) override {
			Window::render(screenDim);

			for(UIContainer* uic : containers) {
				uic->setPixelBoundsFromParent(pixelBounds);
				uic->render();
			}
		}
};

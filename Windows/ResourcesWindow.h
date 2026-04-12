#include "EditorWindow.h"
#include <tuple>
#include "ui.h"


class ResourcesWindow : public EditorWindow {
	public:
		
		vector<GameObject*> savedObjects;


		ResourcesWindow(const Rect& bounds, string name) : 
			EditorWindow(bounds, name)
		{}

		void update(float dt, glm::vec2 mouse) override {
			container.update(mouse);
		} 

		void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
			container.onClick(mouseClick);
		}

		void render(glm::vec2 screenDim) override {
			EditorWindow::render(screenDim);
		}
};

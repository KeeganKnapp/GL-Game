#include "Rendering/RenderEngine.h"


	RenderEngine::RenderEngine(Registry<Component, ComponentID>& reg) : componentRegistry(reg) {}

	void RenderEngine::start() {
		for(auto& [id, objPtr] : componentRegistry.getAll() ) {
			Component* comp = objPtr.get();

			if (auto* cam = dynamic_cast<CameraComponent*>(comp)) {
				camera = cam;
				break;
			}
		}
	}

	void RenderEngine::update(float dt) {
		render(dt);

		if(!camera) { //do this in update until we have a global start func
			for(auto& [id, objPtr] : componentRegistry.getAll() ) {
				Component* comp = objPtr.get();

				if (auto* cam = dynamic_cast<CameraComponent*>(comp)) {
					camera = cam;
					break;
				}
			}

		}
	}


	void RenderEngine::render(float aspect) {
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(-aspect * 1000, aspect * 1000, 1000, -1000, -1, 1);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		if(!camera) return;

		glTranslatef(-camera->pos.x, -camera->pos.y, 0.0f);

		for(auto& [id, objPtr] : componentRegistry.getAll() ) {
			Component* comp = objPtr.get();
			
			if(typeid(*comp) == typeid(RendererComponent)) {
				auto* renderer = dynamic_cast<RendererComponent*>(comp);
				renderer->render();
			}
			else if(typeid(*comp) == typeid(CharacterRendererComponent)) {
				auto* charRenderer = dynamic_cast<CharacterRendererComponent*>(comp);
				charRenderer->render();
			}
		}

	};





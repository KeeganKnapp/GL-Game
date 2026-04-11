#include "Components/CharacterRendererComponent.h"
#include "Components/RendererComponent.h"
#include "registry.h"
#pragma once

class GameObject;

class RenderEngine {
	public:
		Registry<GameObject, ObjectID>& gobjects;
		CameraComponent* camera = nullptr;


	RenderEngine(Registry<GameObject, ObjectID>& reg) : gobjects(reg) {}

	void start() {
		for(auto& [id, objPtr] : gobjects.getAll() ) {
			GameObject* gobj = objPtr.get();
			auto* cam = gobj->getComponent<CameraComponent>();
			if(cam) {
				std::cout << "Camera found!" << std::endl;
				camera = cam;
				break;
			}
		}
	}

	void update(float dt) {
		render(dt);
	}





	void render(float aspect) {
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(-aspect * 1000, aspect * 1000, 1000, -1000, -1, 1);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		if(!camera) return;

		glTranslatef(-camera->pos.x, -camera->pos.y, 0.0f);

		for(auto& [id, objPtr] : gobjects.getAll() ) {
			GameObject* obj = objPtr.get();

			auto* transform = obj->getComponent<TransformComponent>();	
			auto* characterRendererComponent = obj->getComponent<CharacterRendererComponent>();
			auto* rendererComponent = obj->getComponent<RendererComponent>();
			
			if(characterRendererComponent)
			{
				characterRendererComponent->render();	
			}
			else if(rendererComponent)
			{
				rendererComponent->render();	
			}
			else
			{
				continue;
			}

		}

	}





};

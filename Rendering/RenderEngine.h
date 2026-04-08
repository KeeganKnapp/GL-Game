#include "Components/CharacterRendererComponent.h"
#include "Components/RendererComponent.h"
#pragma once

class RenderEngine {
	public:
		vector<GameObject*> worldObjects;
		CameraComponent* camera;


	RenderEngine(vector<GameObject*> worldObjects) {
		this -> worldObjects = worldObjects;
	}

	void start() {
		for(GameObject* obj : worldObjects) {
			auto* cam = obj->getComponent<CameraComponent>();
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

		if(worldObjects.empty()) return;

		for (GameObject* obj : worldObjects) {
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

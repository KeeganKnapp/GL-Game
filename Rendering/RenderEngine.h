#include "Components/CharacterRendererComponent.h"
#include "Components/RendererComponent.h"
#pragma once

class RenderEngine {
	public:
		vector<GameObject*> worldObjects;


	RenderEngine(vector<GameObject*> worldObjects) {
		this -> worldObjects = worldObjects;

	}

	void update(float dt) {
		render(dt);
	}

	void render(float dt) {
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
				return;	
			}

		}

	}





};

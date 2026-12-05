#include "Rendering/RenderEngine.h"
#include "Editor/GameObjectPrefab.h"
#include "Engine/GameObject.h"
#include "Engine/Scene.h"
#include "Editor/ComponentFactory.h"
#include <algorithm>
#include <iostream>


RenderEngine::RenderEngine(Scene& scene) : scene(scene), pausedCamera(createPauseCamera()) {

}

void RenderEngine::start() {
		for(ComponentID id : scene.getAllTComponents<CameraComponent>() ) {
			CameraComponent* cam = dynamic_cast<CameraComponent*>(scene.tryGetComponent(id));

			if (cam && !cam->editorCamera) {
				camera = cam;
				break;
			}
		}
}


CameraComponent RenderEngine::createPauseCamera() {
	CameraComponent camera = CameraComponent(nullptr);
	camera.editorCamera = true;
	return camera;
}

void RenderEngine::update(float dt) {
	render(dt);

	if(!camera) { //find first camera
		for(ComponentID id : scene.getAllTComponents<CameraComponent>() ) {
			CameraComponent* cam = dynamic_cast<CameraComponent*>(scene.tryGetComponent(id));

			if (cam && !cam->editorCamera) {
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


	if(paused) {
		glTranslatef(-pausedCamera.pos.x, -pausedCamera.pos.y, 0.0f);
	}
	else {
		if(!camera) return;
		glTranslatef(-camera->pos.x, -camera->pos.y, 0.0f);
	}
	
	std::vector<ComponentID> rendererComponents = scene.getAllTComponents<RendererComponent>();
	std::vector<ComponentID> characterRendererComponents = scene.getAllTComponents<CharacterRendererComponent>();
	

	//render axes
	GameObject* selectedObject = scene.tryGetGameObject(selectedObjectID);

	if(selectedObject && paused) {
		glPushMatrix();
		glTranslatef(selectedObject->transform.pos.x, selectedObject->transform.pos.y, 0.0f);
		drawAxes();
		glPopMatrix();
	}


	if(rendererComponents.size() > 0) {
		for(ComponentID id : rendererComponents ) {
			Component* comp = scene.tryGetComponent(id);
			auto* renderer = dynamic_cast<RendererComponent*>(comp);

			if(renderer)
				renderer->render();
		}
	}

	if(characterRendererComponents.size() > 0) {
		for(ComponentID id : characterRendererComponents ) {
			Component* comp = scene.tryGetComponent(id);
			auto* charRenderer = dynamic_cast<CharacterRendererComponent*>(comp);

			if(charRenderer)
				charRenderer->render();
		}

	}

};




void RenderEngine::drawAxes() {
	glDisable(GL_TEXTURE_2D);
	//y
	glColor3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_LINES);
		glVertex2f(0.0, 0.0f-400);
		glVertex2f(0.0f, 0.0f);
	glEnd();

	//y arrow
	glBegin(GL_TRIANGLES);
		glVertex2f(0.0f-10, 0.0f-400);
		glVertex2f(0.0f, 0.0f-415);
		glVertex2f(0.0f+10, 0.0f-400);
	glEnd();

	glColor3f(1.0f, 0.0f, 0.0f);
	glBegin(GL_LINES);
		glVertex2f(0.0f, 0.0f);
		glVertex2f(0.0f+400, 0.0f);
	glEnd();

	//y arrow
	glBegin(GL_TRIANGLES);
		glVertex2f(0.0f+400, 0.0f-10);
		glVertex2f(0.0f+415, 0.0f);
		glVertex2f(0.0f+400, 0.0f+10);
	glEnd();
	//x 
	glBegin(GL_LINES);
		glVertex2f(0.0f, 0.0f);
		glVertex2f(0.0f + 100, 0.0f);
	glEnd();

	//x arrow
	glBegin(GL_TRIANGLES);
		glVertex2f(0.0f + 100, 0.0f-5);
		glVertex2f(0.0f + 105, 0.0f);
		glVertex2f(0.0f + 100, 0.0f+5);
	glEnd();
	
	glColor3f(0.0f, 0.0f, 0.0f);
	glEnable(GL_TEXTURE_2D);
}



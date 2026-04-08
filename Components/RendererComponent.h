#include "Components/TransformComponent.h"
#include <GL/glut.h>
#include <GL/freeglut.h>


class RendererComponent : public Component {
	public:
		TransformComponent* ownerTransform;	
		GLuint texID;


	RendererComponent(GLuint texID) : texID(texID) {}

	void start() override {
		ownerTransform = owner->getComponent<TransformComponent>();
	}

	UIDefinition getUI() override {
		return {
			UIElementType::ExpansionPanel,
			"Renderer",
			{
				{UIElementType::Element, "Texture ID: " + std::to_string(texID)}
			}
		};
	}

	void render() {
		glPushMatrix();
		glTranslatef(ownerTransform->pos.x, ownerTransform->pos.y, 0.0f);

		glEnable(GL_TEXTURE_2D);

		glBindTexture(GL_TEXTURE_2D, texID);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		float tileW = 64.0f;
		float tileH = 64.0f;

		float u = ownerTransform->scale.x / tileW;
		float v = ownerTransform->scale.y / tileH;

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(-ownerTransform->scale.x/2, -ownerTransform->scale.y/2);
		glTexCoord2f(u,    0.0f); glVertex2f( ownerTransform->scale.x/2, -ownerTransform->scale.y/2);
		glTexCoord2f(u,    v);    glVertex2f( ownerTransform->scale.x/2,  ownerTransform->scale.y/2);
		glTexCoord2f(0.0f, v);    glVertex2f(-ownerTransform->scale.x/2,  ownerTransform->scale.y/2);
		glEnd();

		glPopMatrix();
		glDisable(GL_TEXTURE_2D);
	}
	

};

#include "Components/RendererComponent.h"
#include "Components/TransformComponent.h"
#include "Engine/GameObject.h"
#include "ui-bridge.h"

void RendererComponent::setTexture(GLuint id) {
	texID = id;
}

void RendererComponent::start()  {
}

UIDefinition RendererComponent::getUI()  {
	return UIDefinition{
		.type = UIElementType::ExpansionPanel,
		.label = "Renderer",
		.children = std::vector<UIDefinition>{
			{
				.type = UIElementType::Element, 
				.label = "Texture ID: " + std::to_string(texID)
			}
		}
	};
}

void RendererComponent::render() {
	TransformComponent& ownerTransform = owner->transform;


	glPushMatrix();
	glTranslatef(ownerTransform.pos.x, ownerTransform.pos.y, 0.0f);

	glEnable(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, texID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	float tileW = 64.0f;
	float tileH = 64.0f;

	float u = ownerTransform.scale.x / tileW;
	float v = ownerTransform.scale.y / tileH;

	glBegin(GL_QUADS);
	glTexCoord2f(0.0f, 0.0f); glVertex2f(-ownerTransform.scale.x/2, -ownerTransform.scale.y/2);
	glTexCoord2f(u,    0.0f); glVertex2f( ownerTransform.scale.x/2, -ownerTransform.scale.y/2);
	glTexCoord2f(u,    v);    glVertex2f( ownerTransform.scale.x/2,  ownerTransform.scale.y/2);
	glTexCoord2f(0.0f, v);    glVertex2f(-ownerTransform.scale.x/2,  ownerTransform.scale.y/2);
	glEnd();

	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}


void RendererComponent::drawAxes() {
	TransformComponent& ownerTransform = owner->transform;

	glPushMatrix();
	glTranslatef(ownerTransform.pos.x, ownerTransform.pos.y, 0.0f);

	glEnable(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, texID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	float tileW = 64.0f;
	float tileH = 64.0f;

	float u = ownerTransform.scale.x / tileW;
	float v = ownerTransform.scale.y / tileH;

	glBegin(GL_QUADS);
	glTexCoord2f(0.0f, 0.0f); glVertex2f(-ownerTransform.scale.x/2, -ownerTransform.scale.y/2);
	glTexCoord2f(u,    0.0f); glVertex2f( ownerTransform.scale.x/2, -ownerTransform.scale.y/2);
	glTexCoord2f(u,    v);    glVertex2f( ownerTransform.scale.x/2,  ownerTransform.scale.y/2);
	glTexCoord2f(0.0f, v);    glVertex2f(-ownerTransform.scale.x/2,  ownerTransform.scale.y/2);
	glEnd();

	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}


json RendererComponent::serialize() const {
	return {
		{"type" , getTypeName()},
		{"texture_name" , this->textureName}
	};
		
}

std::string RendererComponent::getTypeName() const {
	return "RendererComponent";
}

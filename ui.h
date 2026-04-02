#include <string>
#include <iostream>
#include <glm/glm.hpp>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <functional>
#include "Windows/Window.h"
#include <tuple>
#include <vector>
#pragma once

/*
struct UIButton {
	std::string label;
	Rect bounds;
	Rect pixelBounds;
	bool isHovered = false;
	float px = 0, py = 0, pw = 0, ph = 0;
	std::function<void()> onClick;


	Rect getPixelBounds(int parentWidth, int parentHeight) const {
		glm::vec2 pos{bounds.pos.x * parentWidth, bounds.pos.y * parentHeight};
		glm::vec2 scale{bounds.scale.x * parentWidth, bounds.scale.y * parentHeight};
		return {pos, scale};
	}

	void render(Rect parentPixelBounds) {
		pixelBounds = getPixelBounds(parentPixelBounds.scale.x, parentPixelBounds.scale.y);
		px = parentPixelBounds.pos.x + pixelBounds.pos.x;
		py = parentPixelBounds.pos.y + pixelBounds.pos.y;
		pw = pixelBounds.scale.x;
		ph = pixelBounds.scale.y;

		glViewport((int)px, (int)py, (int)pw, (int)ph);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		glDisable(GL_TEXTURE_2D);


		glColor3f(0.7f, 0.7f, 0.7f);
		if(isHovered)
			glColor3f(0.4f, 0.4f, 0.4f);

		glBegin(GL_QUADS);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();

		glColor3f(0.0f, 0.0f, 0.0f);
		glLineWidth(5.0f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();

		glTranslatef(-0.25f, 0, 0.0f);
		glScalef(0.002f, 0.005f, 1.0f);

		for(char c : label) {
			glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
		}

	}

	void checkHover(glm::vec2 mouse) {

		if(
		mouse.x >= px && 
		mouse.x <= px + pw && 
		mouse.y >= py &&
		mouse.y <= py + ph
		)
		{
			isHovered = true;
			std::cout << "Hover! at " << mouse.x << ", " << mouse.y << std::endl;
		}
		else
			isHovered = false;
	}
};
*/






class UIElement {
public:
	std::string label;
	Rect bounds;
	Rect pixelBounds;
	glm::vec3 color = {0.5f, 0.5f, 0.5f};

	float px = 0, py = 0, pw = 0, ph = 0;

	virtual ~UIElement() = default;

	UIElement(std::string label, const Rect& bounds) : label(label), bounds(bounds)
	{}

	virtual void setColor(glm::vec3 col) {
		color = col;
	}

	virtual void onClick(std::tuple<glm::vec2, int, int>) {

	}

	virtual int getContentLength() {
		return 1;
	}

	virtual int getHeight() {
		return 1;
	}

	virtual void setPixelBoundsFromParent(const Rect& parentPixelBounds) {
		Rect localPixels = {
			{
				bounds.pos.x * parentPixelBounds.scale.x,
				bounds.pos.y * parentPixelBounds.scale.y
			},
			{
				bounds.scale.x * parentPixelBounds.scale.x,
				bounds.scale.y * parentPixelBounds.scale.y
			}
		};

		pixelBounds.pos.x = parentPixelBounds.pos.x + localPixels.pos.x;
		pixelBounds.pos.y = parentPixelBounds.pos.y + localPixels.pos.y;
		pixelBounds.scale = localPixels.scale;
	}

	virtual void setPixelBoundsDirect(const Rect& absPixelBounds) {
		pixelBounds = absPixelBounds;

	}

	virtual void update(glm::vec2 mouse) {}

	virtual void render() { //renders based off of percentage bounds of parent
		px = pixelBounds.pos.x;
		py = pixelBounds.pos.y;
		pw = pixelBounds.scale.x;
		ph = pixelBounds.scale.y;

		glViewport((int)px, (int)py, (int)pw, (int)ph);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		glDisable(GL_TEXTURE_2D);


		glColor3f(color.x, color.y, color.z);

		glBegin(GL_QUADS);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();

		glColor3f(0.0f, 0.0f, 0.0f);
		glLineWidth(5.0f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();

		glTranslatef(-0.25f, 0, 0.0f);
		glScalef(0.002f, 0.005f, 1.0f);

		for(char c : label) {
			glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
		}

	}

};

class UIExpansionContent : public UIElement {
public:

	std::vector<UIElement*> elements;

	UIExpansionContent(const Rect& bounds) : UIElement("", bounds)
	{

	}

	void addElement(UIElement* el) {
		elements.push_back(el);
	}

	int getContentLength() override {
		return elements.size();
	}

	void render() override {
		glViewport((int)pixelBounds.pos.x,
	     (int)pixelBounds.pos.y,
	     (int)pixelBounds.scale.x,
	     (int)pixelBounds.scale.y);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		glDisable(GL_TEXTURE_2D);

		glColor3f(color.x, color.y, color.z);
		glBegin(GL_QUADS);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();

		glColor3f(0.0f, 0.0f, 0.0f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();

		renderElements();


	}

	void renderElements() {
		


	}

};

class UIExpansionPanel : public UIElement {
public:
	bool isExpanded = false;
	bool isHovered = false;
	UIExpansionContent* content;
	float elementPaddingPct = 0.001;
	glm::vec3 hoverColor;


	UIExpansionPanel(std::string label, const Rect& bounds) : UIElement(label, bounds), content(new UIExpansionContent(bounds))
	{
		hoverColor = color - glm::vec3(0.2f, 0.2f, 0.2f);
	}

	int getContentLength() override {
		return content->getContentLength();
	}

	int getHeight() override {
		if(isExpanded) {
			return 1 + getContentLength();
		}
		else
			return 1;

	}


	void setColor(glm::vec3 col) override {
		color = col;
		hoverColor = color - glm::vec3(0.2f, 0.2f, 0.2f);
		content->setColor(hoverColor);
	}

	void update(glm::vec2 mouse) override {
		if(isExpanded) {
			content->update(mouse);
		}

		//expandedBounds.scale.y = expandedBounds.scale.y + expandedBounds.scale.y * std::size(elements);

		isHovered = checkHover(mouse);
	}

	void addElement(UIElement* el) {
		content->addElement(el);
	}


	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		glm::vec2 pos = std::get<0>(mouseClick);
		int button = std::get<1>(mouseClick);
		int state = std::get<2>(mouseClick);

		if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
			if(checkHover(pos)) {
				isExpanded = !isExpanded;
			}
		}
	}

	void render() override {
		UIElement::render();	

		if (isExpanded) {
			Rect contentBounds = {
			{ px, py-ph*content->getContentLength() },
			{ pw, ph*content->getContentLength() }
			};

			content->setPixelBoundsDirect(contentBounds);

			content->render();
		}


	}	


	void renderContents() {

	}


	bool checkHover(glm::vec2 mouse) {
		if(
			mouse.x >= px && 
			mouse.x <= px + pw && 
			mouse.y >= py &&
			mouse.y <= py + ph
		)
		{
			return true;
		}
		else {
			return false;
		}
	}
};





struct UIContainer {
	std::string label;
	Rect bounds;
	Rect pixelBounds;
	float px = 0, py = 0, pw = 0, ph = 0;
	std::vector<UIElement*> elements;


	float rowHeightPx = 40.0f;
	float spacingPx = 6.0f;
	float paddingPx = 8.0f;
	float scrollOffsetPx = 0.0f;

	Rect getPixelBounds(int parentWidth, int parentHeight) const {
		glm::vec2 pos{bounds.pos.x * parentWidth, bounds.pos.y * parentHeight};
		glm::vec2 scale{bounds.scale.x * parentWidth, bounds.scale.y * parentHeight};
		return {pos, scale};
	}

	void layoutElements() {
		int count = (int)elements.size();
		if (count == 0) return;

		for (int i = 0; i < elements.size(); i++) {
			int elSize = elements[i]->getHeight();
			Rect rowRect = {
				{
					px + paddingPx,
					py + ph - paddingPx - rowHeightPx*elSize * (i + 1) - spacingPx * i + scrollOffsetPx
				},
				{
					pw - 2 * paddingPx,
					rowHeightPx
				}
			};

			elements[i]->setPixelBoundsDirect(rowRect);
		}
	}

	void update(glm::vec2 mouse) {
		for(UIElement* el : elements) {
			el->update(mouse);
		}
	}

	void onClick(std::tuple<glm::vec2, int, int> mouseClick) {
		for(UIElement* el : elements) {
			el->onClick(mouseClick);	
		}
	}

	void render(Rect parentPixelBounds) {
		pixelBounds = getPixelBounds(parentPixelBounds.scale.x, parentPixelBounds.scale.y);
		px = parentPixelBounds.pos.x + pixelBounds.pos.x;
		py = parentPixelBounds.pos.y + pixelBounds.pos.y;
		pw = pixelBounds.scale.x;
		ph = pixelBounds.scale.y;

		glViewport((int)px, (int)py, (int)pw, (int)ph);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		glDisable(GL_TEXTURE_2D);


		glColor3f(0.7f, 0.7f, 0.7f);
		glBegin(GL_QUADS);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();

		glColor3f(0.0f, 0.0f, 0.0f);
		glLineWidth(5.0f);
		glBegin(GL_LINE_LOOP);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f( 1.0f, -1.0f);
		glVertex2f( 1.0f,  1.0f);
		glVertex2f(-1.0f,  1.0f);
		glEnd();



		glTranslatef(-0.9f, 0.9f, 0.0f);
		glScalef(0.001f, 0.0005f, 1.0f);

		for(char c : label) {
			glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
		}


		glTranslatef(0.0f, 0.0f, 0.0f);
		glScalef(1.0f, 1.0f, 1.0f);

		layoutElements();
		renderElements();


	}

	void renderElements() {
		for(UIElement* el : elements) {
			el->render();	
		}
	}

	void checkHover(glm::vec2 mouse) {
		/*
		if(
		mouse.x >= px && 
		mouse.x <= px + pw && 
		mouse.y >= py &&
		mouse.y <= py + ph
		)
			isHovered = true;
		else
			isHovered = false;
		*/
	}
};




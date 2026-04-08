#pragma once

#include <functional>
#include <string>
#include <tuple>
#include <vector>
#include <cmath>

#include <glm/glm.hpp>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include "ui-bridge.h"

#include "Windows/Window.h"
#include "Engine/Component.h"

class GameObject;
class UIListLayout;
class UIElement;



class UIElement {
public:
	std::string label;
	Rect bounds;       // relative when parent assigns via setPixelBoundsFromParent
	Rect pixelBounds;  // absolute pixels
	glm::vec3 color {0.5f, 0.5f, 0.5f};
	bool draggable = false;

	UIElement(std::string label, const Rect& bounds) : label(std::move(label)), bounds(bounds) {}
	virtual ~UIElement() = default;

	virtual void setColor(const glm::vec3& col) { color = col; }

	virtual float getPreferredHeightPx(const UIListLayout& layout) const;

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

	virtual int getHeightUnits() const { return 1; }

	virtual void update(glm::vec2) {}
	virtual void onClick(std::tuple<glm::vec2, int, int>) {}

	virtual bool checkHover(glm::vec2 mouse) const {
		return mouse.x >= pixelBounds.pos.x &&
		mouse.x <= pixelBounds.pos.x + pixelBounds.scale.x &&
		mouse.y >= pixelBounds.pos.y &&
		mouse.y <= pixelBounds.pos.y + pixelBounds.scale.y;
	}

protected:
	static void beginPixelRect(const Rect& r) {
		glViewport((int)r.pos.x, (int)r.pos.y, (int)r.scale.x, (int)r.scale.y);
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		glDisable(GL_TEXTURE_2D);
	}

	static void drawBox(const glm::vec3& col) {
		glColor3f(col.x, col.y, col.z);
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
	}

	static void drawLabelLeft(const std::string& text) {
		glTranslatef(-0.9f, 0.0f, 0.0f);
		glScalef(0.001f, 0.005f, 1.0f);
		for (char c : text) glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
	}

public:
	virtual void render() {
		beginPixelRect(pixelBounds);
		drawBox(color);
		drawLabelLeft(label);
	}
};

class UIListLayout {
public:
	float rowHeightPx = 40.0f;
	float spacingPx = 6.0f;
	float paddingPx = 8.0f;

	Rect contentRect(const Rect& outer, float headerHeightPx = 0.0f) const {
		return {
			{ outer.pos.x + paddingPx, outer.pos.y + paddingPx },
			{ outer.scale.x - 2.0f * paddingPx, outer.scale.y - headerHeightPx - 2.0f * paddingPx }
		};
	}

	int estimateExtraRows(int elementCount) const {
		if (elementCount <= 1) return (int)std::ceil((paddingPx * 2.0f) / rowHeightPx);
		float extraPx = paddingPx * 2.0f + spacingPx * (elementCount - 1);
		return (int)std::ceil(extraPx / rowHeightPx);
	}

	void layoutVertical(const Rect& contentBounds, std::vector<UIElement*>& elements) const;
};

inline float UIElement::getPreferredHeightPx(const UIListLayout& layout) const {
    return layout.rowHeightPx;
}

inline void UIListLayout::layoutVertical(const Rect& contentBounds, std::vector<UIElement*>& elements) const {
    float currentY = contentBounds.pos.y + contentBounds.scale.y;

    for (size_t i = 0; i < elements.size(); ++i) {
        UIElement* el = elements[i];
        float h = el->getPreferredHeightPx(*this);

        currentY -= h;
        el->setPixelBoundsDirect({
            { contentBounds.pos.x, currentY },
            { contentBounds.scale.x, h }
        });

        if (i + 1 < elements.size()) {
            currentY -= spacingPx;
        }
    }
}

class UIPanel : public UIElement {
public:
	UIPanel(std::string label, const Rect& bounds) : UIElement(std::move(label), bounds) {}
};

class UIContainer : public UIElement {
public:
	UIElement* header;
	std::vector<UIElement*> elements;
	UIListLayout layout;
	bool showHeader = true;

	UIContainer(std::string label, const Rect& bounds)
	: UIElement("", bounds), header(new UIPanel(std::move(label), {{0,0},{1,1}})) {}

	int getHeightUnits() const override {
		int total = showHeader ? 1 : 0;
		for (UIElement* el : elements) total += el->getHeightUnits();
		total += layout.estimateExtraRows((int)elements.size());
		return total;
	}

	float getPreferredHeightPx(const UIListLayout& layoutRef) const override {
		float total = showHeader ? layout.rowHeightPx : 0.0f;

		if (!elements.empty()) {
			total += layout.paddingPx * 2.0f;
			total += layout.spacingPx * (elements.size() - 1);
		} else {
			//total += layout.paddingPx * 2.0f;
		}

		for (UIElement* el : elements) {
			total += el->getPreferredHeightPx(layout);
		}

		return total;
	}

	void addElement(UIElement* el) { elements.push_back(el); }

	void setColor(const glm::vec3& col) override {
		color = col;
	}

	void update(glm::vec2 mouse) override {
		layoutChildren();
		for (UIElement* el : elements) {
			el->update(mouse);
		}
	}

	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		layoutChildren();
		for (UIElement* el : elements) {
			el->onClick(mouseClick);
		}
	}

	virtual float getHeaderHeightPx() const {
		return showHeader ? layout.rowHeightPx : 0.0f;
	}

	virtual Rect getHeaderBounds() const {
		return {
			{ pixelBounds.pos.x, pixelBounds.pos.y + pixelBounds.scale.y - getHeaderHeightPx() },
			{ pixelBounds.scale.x, getHeaderHeightPx() }
		};
	}

	virtual Rect getContentBounds() const {
		return layout.contentRect(pixelBounds, getHeaderHeightPx());
	}

	virtual void layoutChildren() {
		Rect content = getContentBounds();
		layout.layoutVertical(content, elements);
	}

	void render() override {
		beginPixelRect(pixelBounds);
		drawBox(color);

		if (showHeader) {
			header->setPixelBoundsDirect(getHeaderBounds());
			header->render();
		}

		layoutChildren();
		for (UIElement* el : elements) el->render();
	}
};

class UIExpansionPanel : public UIElement {
public:
	UIElement* header;
	UIContainer* content;
	bool isExpanded = false;
	bool isHovered = false;
	glm::vec3 hoverColor {0.3f, 0.3f, 0.3f};
	UIListLayout layout;

	UIExpansionPanel(std::string label, const Rect& bounds)
		: UIElement(std::move(label), bounds),
		header(new UIPanel(this->label, {{0,0},{1,1}})),
		content(new UIContainer("", {{0,0},{1,1}}))
	{
		content->showHeader = false;
		content->header->label = "";
		content->layout = layout;
	}

	void addElement(UIElement* el) { content->addElement(el); }

	float getPreferredHeightPx(const UIListLayout& layoutRef) const override {
		float total = layout.rowHeightPx; // header

		if (isExpanded) {
			total += content->getPreferredHeightPx(layout);
		}

		return total;
	}

	int getHeightUnits() const override {
		if (!isExpanded) return 1;
		return 1 + content->getHeightUnits() - 1; // content already counts its own header; we suppress that visually below
	}

	void setColor(const glm::vec3& col) override {
		color = col;
		hoverColor = col - glm::vec3(0.2f, 0.2f, 0.2f);
		header->setColor(col);
		content->setColor(hoverColor);
		for (UIElement* el : content->elements) {
			el->setColor(col - glm::vec3(0.1f, 0.1f, 0.1f));
		}
	}

	Rect getHeaderBounds() const {
		float headerHeight = layout.rowHeightPx;
		return {
			{ pixelBounds.pos.x, pixelBounds.pos.y + pixelBounds.scale.y - headerHeight },
			{ pixelBounds.scale.x, headerHeight }
		};
	}

	Rect getContentBounds() const {
		float headerHeight = layout.rowHeightPx;
		return {
			{ pixelBounds.pos.x, pixelBounds.pos.y },
			{ pixelBounds.scale.x, pixelBounds.scale.y - headerHeight }
		};
	}

	bool checkHover(glm::vec2 mouse) const override {
		Rect hb = getHeaderBounds();
		return mouse.x >= hb.pos.x && mouse.x <= hb.pos.x + hb.scale.x &&
		mouse.y >= hb.pos.y && mouse.y <= hb.pos.y + hb.scale.y;
	}

	void update(glm::vec2 mouse) override {
		isHovered = checkHover(mouse);
		header->setColor(isHovered ? hoverColor : color);

		if (isExpanded) {
			content->setPixelBoundsDirect(getContentBounds());
			content->layoutChildren();
			content->update(mouse);
		}
	}


	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		glm::vec2 pos = std::get<0>(mouseClick);
		int button = std::get<1>(mouseClick);
		int state = std::get<2>(mouseClick);

		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
			isExpanded = !isExpanded;
			return;
		}

		if (isExpanded) {
			content->setPixelBoundsDirect(getContentBounds());
			content->layoutChildren();
			content->onClick(mouseClick);
		}
	}

	void render() override {
		header->setPixelBoundsDirect(getHeaderBounds());
		header->render();

		if (!isExpanded) return;

		Rect contentBounds = getContentBounds();
		content->setPixelBoundsDirect(contentBounds);

		// Render a body without a duplicate header
		beginPixelRect(contentBounds);
		drawBox(content->color);
		content->layoutChildren();
		for (UIElement* el : content->elements) el->render();
	}
};

class UIButton : public UIElement {
public:
	std::function<void()> onClickCallback;

	UIButton(std::string label, const Rect& bounds, std::function<void()> cb)
	: UIElement(std::move(label), bounds), onClickCallback(std::move(cb)) {}

	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		glm::vec2 pos = std::get<0>(mouseClick);
		int button = std::get<1>(mouseClick);
		int state = std::get<2>(mouseClick);
		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
			onClickCallback();
		}
	}
};

class UIReadOnlyField : public UIElement {
public:
	std::function<std::string()> valueProvider;	


	UIReadOnlyField(std::string label, const Rect& bounds, std::function<std::string()> vp) : UIElement(std::move(label), bounds), valueProvider(std::move(vp)) {}


	void render() override {
		beginPixelRect(pixelBounds);
		drawBox(color);

		std::string valueStr = valueProvider();
		drawLabelLeft(label + ": " + valueStr);
	}
};


class UIButtonToggle : public UIElement {
public:
	bool toggled = false;
	glm::vec3 onColor {0.5f, 0.5f, 0.5f};
	glm::vec3 offColor {0.7f, 0.7f, 0.7f};
	std::function<void(bool)> onToggleCallback;

	UIButtonToggle(std::string label, const Rect& bounds, std::function<void(bool)> cb)
	: UIElement(std::move(label), bounds), onToggleCallback(std::move(cb)) {}

	void setColor(const glm::vec3& col) override {
		offColor = col;
		onColor = col - glm::vec3(0.2f, 0.2f, 0.2f);
		color = toggled ? onColor : offColor;
	}

	void update(glm::vec2) override {
		color = toggled ? onColor : offColor;
	}

	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		glm::vec2 pos = std::get<0>(mouseClick);
		int button = std::get<1>(mouseClick);
		int state = std::get<2>(mouseClick);
		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
			toggled = !toggled;
			onToggleCallback(toggled);
		}
	}
};


class UIFactory {
public:
	static UIFactory& instance() {
		static UIFactory factory;
		return factory;
	}

	UIFactory(const UIFactory&) = delete;
	UIFactory& operator=(const UIFactory&) = delete;

	static UIElement* createUIFromDefinition(const UIDefinition& def) {
		glm::vec3 col = getColorForElementType(def.type);
		switch (def.type) {
			case UIElementType::Container: {
				UIContainer* container = new UIContainer(def.label, {{0,0},{1,1}});
				for (const UIDefinition& childDef : def.children) {
					container->addElement(createUIFromDefinition(childDef));
				}
				container->setColor(col);
				return container;
			}
			case UIElementType::Button: {
				UIButton* button = new UIButton(def.label, {{0,0},{1,1}}, def.onClickCallback);
				button->setColor(col);
				return button;
			}

			case UIElementType::ToggleButton: {
				UIButtonToggle* toggleButton = new UIButtonToggle(def.label, {{0,0},{1,1}}, def.onToggleCallback);
				toggleButton->setColor(col);
				return toggleButton;
			}
			case UIElementType::ExpansionPanel: {
				UIExpansionPanel* expPanel = new UIExpansionPanel(def.label, {{0,0},{1,1}});
				for (const UIDefinition& childDef : def.children) {
					expPanel->addElement(createUIFromDefinition(childDef));
				}
				expPanel->setColor(col);
				return expPanel;
			}
			case UIElementType::ReadOnlyField: {
				UIReadOnlyField* roField = new UIReadOnlyField(def.label, {{0,0},{1,1}}, def.readOnlyValueCallback);
				roField->setColor(col);
				return roField;
			}
			default: {
				UIElement* uiel = new UIElement(def.label, {{0,0},{1,1}});
				uiel->setColor(col);
				return uiel;
			}
		}
		
	}

	static UIElement* createUIForGameObject(GameObject* obj) {
		UIContainer* container = new UIContainer(obj->name, {{0,0},{1,1}});
		for (Component* comp : obj->getAllComponents()) {
			container->addElement(createUIFromDefinition(comp->getUI()));
		}
		return container;
	}


	static glm::vec3 getColorForElementType(UIElementType type) {
		switch (type) {
			case UIElementType::Container: return {0.6f, 0.6f, 0.9f};
			case UIElementType::Button: return {0.5f, 0.8f, 0.5f};
			case UIElementType::ToggleButton: return {0.8f, 0.5f, 0.5f};
			case UIElementType::ExpansionPanel: return {0.5f, 0.5f, 0.8f};
			default: return {0.7f, 0.7f, 0.7f};
		}
	}
private:
	UIFactory() = default;

};

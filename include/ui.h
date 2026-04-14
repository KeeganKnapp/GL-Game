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

#include "registry.h"
#include "Engine/Component.h"
#include "Engine/GameObject.h"
#include "Editor/GameObjectPrefab.h"

class GameObject;
class UIListLayout;
class UIElement;

struct Rect{
	glm::vec2 pos; //bottom left, as percentage of parent
	glm::vec2 scale; //width/height, as percentage of parent
};

class UIFactory {
public:	
	Registry<UIElement, UIElementID> uiElements;

	static UIFactory& instance() {
		static UIFactory factory;
		return factory;
	}

	UIFactory(const UIFactory&) = delete;
	UIFactory& operator=(const UIFactory&) = delete;

	static UIElement* getUIElement(UIElementID id);
	static UIElementID createUIElement(UIElementType);
	static UIElementID createUIFromDefinition(const UIDefinition& def);
	static UIElementID createUIForGameObject(unsigned int, Registry<GameObject, ObjectID>&, Registry<Component, ComponentID>&);
	static UIElementID createUIForPrefab(unsigned int, Registry<GameObjectPrefab, PrefabID>&, std::function<void(PrefabID)> onSelectCallback);
	static glm::vec3 getColorForElementType(UIElementType type);
private:
	UIFactory() = default;
};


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

	static void drawLabelLeft(const std::string& text, float scaleX) {
		glTranslatef(-0.9f, -0.05f, 0.0f);
		float xs = scaleX == 1.0f ? scaleX : 5;
		glScalef(0.001f*xs/1.5, 0.006f, 1.0f);
		for (char c : text) glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
	}

public:
	virtual void render() {
		beginPixelRect(pixelBounds);
		drawBox(color);
		drawLabelLeft(label, bounds.scale.x);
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

	void layoutVertical(const Rect& contentBounds, std::vector<UIElementID>& elements) const;
};

inline float UIElement::getPreferredHeightPx(const UIListLayout& layout) const {
    return layout.rowHeightPx;
}

inline void UIListLayout::layoutVertical(const Rect& contentBounds, std::vector<UIElementID>& elements) const {
    float currentY = contentBounds.pos.y + contentBounds.scale.y;
	
    int i = 0;
    for (UIElementID id : elements) {
        UIElement* el = UIFactory::getUIElement(id);
        float h = el->getPreferredHeightPx(*this);

        currentY -= h;
        el->setPixelBoundsDirect({
            { contentBounds.pos.x, currentY },
            { contentBounds.scale.x, h }
        });

        if (i + 1 < elements.size()) {
            currentY -= spacingPx;
        }

	i++;
    }
}

class UIPanel : public UIElement {
public:
	UIPanel(std::string label, const Rect& bounds) : UIElement(std::move(label), bounds) {}
};

class UIContainer : public UIElement {
public:
	UIElement* header;
	std::vector<UIElementID> elements;
	UIListLayout layout;
	bool showHeader = true;

	UIContainer(std::string label, const Rect& bounds)
	: UIElement("", bounds), header(new UIPanel(std::move(label), {{0,0},{1,1}})) {}

	int getHeightUnits() const override {
		int total = showHeader ? 1 : 0;
		for (auto& [id, ptr] : UIFactory::instance().uiElements.getAll()) {
			UIElement* el = ptr.get();

			if (!el) continue;
			total += el->getHeightUnits();
		}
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

		for (UIElementID id: elements) {
			UIElement* el = UIFactory::getUIElement(id);
			total += el->getPreferredHeightPx(layout);
		}

		return total;
	}

	void addElement(UIElementID id) {
		elements.push_back(id);
	}

	void setColor(const glm::vec3& col) override {
		color = col;
	}

	void update(glm::vec2 mouse) override {
		layoutChildren();
		for (UIElementID id : elements) {
			UIElement* el = UIFactory::getUIElement(id);
			el->update(mouse);
		}
	}

	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		layoutChildren();
		for (UIElementID id : elements) {
			UIElement* el = UIFactory::getUIElement(id);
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
		for (UIElementID id : elements) UIFactory::getUIElement(id)->render();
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

	void addElement(UIElementID id) { content->addElement(id); }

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
		for (UIElementID id : content->elements) {
			UIFactory::getUIElement(id)->setColor(col - glm::vec3(0.1f, 0.1f, 0.1f));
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
		for (UIElementID id : content->elements) UIFactory::getUIElement(id)->render();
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
		drawLabelLeft(label + ": " + valueStr, bounds.scale.x);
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

class UIPrefab : public UIElement {
public:
	PrefabID prefabID;
	bool selected = false;
	glm::vec3 onColor = {0.5f, 0.5f, 0.5f};
	glm::vec3 offColor = {0.7f, 0.7f, 0.7f};
	std::function<void(PrefabID)> onClickCallback;

	UIPrefab(std::string label, const Rect& bounds, std::function<void(PrefabID)> cb, PrefabID prefabID)
	: UIElement(std::move(label), bounds), prefabID(prefabID), onClickCallback(cb) {
	}

	void update(glm::vec2 mouse) override {
		color = selected ? onColor : offColor;
	}

	void setColor(const glm::vec3& col) override 
	{ 
		color = col; 
		offColor = col;
		onColor = col - glm::vec3(0.2f, 0.2f, 0.2f);
	}
		
	
	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		glm::vec2 pos = std::get<0>(mouseClick);
		int button = std::get<1>(mouseClick);
		int state = std::get<2>(mouseClick);
		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
			selected = !selected; 
			onClickCallback(prefabID);
		}

	}
};



UIElement* UIFactory::getUIElement(UIElementID id) {
	return instance().uiElements.tryGet(id);
}


UIElementID UIFactory::createUIFromDefinition(const UIDefinition& def) {
	glm::vec3 col = getColorForElementType(def.type);
	
	UIElementID elID;
	switch (def.type) {

		case UIElementType::Container: {
			elID = instance().uiElements.add(std::make_unique<UIContainer>(
				def.label,
				Rect{{0,0}, {1,1}}
			));

			UIContainer* el = dynamic_cast<UIContainer*>(getUIElement(elID));

			for (const UIDefinition& childDef : def.children) {
				el->addElement(createUIFromDefinition(childDef));
			}

			el->setColor(col);
			break;
		}
		case UIElementType::Button: {
			elID = instance().uiElements.add(std::make_unique<UIButton>(
				def.label,
				Rect{{0,0}, {1,1}},
				def.onClickCallback
			));


			UIButton* el = dynamic_cast<UIButton*>(getUIElement(elID));

			el->setColor(col);
			break;
		}

		case UIElementType::ToggleButton: {
			elID = instance().uiElements.add(std::make_unique<UIButtonToggle>(
				def.label,
				Rect{{0,0}, {1,1}},
				def.onToggleCallback
			));

			UIButtonToggle* el = dynamic_cast<UIButtonToggle*>(getUIElement(elID));


			el->setColor(col);
			break;
		}
		case UIElementType::ExpansionPanel: {
			elID = instance().uiElements.add(std::make_unique<UIExpansionPanel>(
				def.label,
				Rect{{0,0}, {1,1}}
			));

			UIExpansionPanel* el = dynamic_cast<UIExpansionPanel*>(getUIElement(elID));


			for (const UIDefinition& childDef : def.children) {
				el->addElement(createUIFromDefinition(childDef));
			}
			el->setColor(col);
			break;
		}
		case UIElementType::ReadOnlyField: {
			elID = instance().uiElements.add(std::make_unique<UIReadOnlyField>(
				def.label,
				Rect{{0,0}, {1,1}},
				def.readOnlyValueCallback
			));

			UIReadOnlyField* el = dynamic_cast<UIReadOnlyField*>(getUIElement(elID));


			el->setColor(col);
			break;
		}
		default: {
			elID = instance().uiElements.add(std::make_unique<UIElement>(
				def.label,
				Rect{{0,0}, {1,1}}
			));

			UIElement* el = (getUIElement(elID));

			el->setColor(col);
			break;
		}
	}

	return elID;

}

UIElementID UIFactory::createUIForGameObject(unsigned int id, Registry<GameObject, ObjectID>& gobjReg, Registry<Component, ComponentID>& compReg) {
	GameObject& gobj = gobjReg.get(id);

	UIContainer* container = new UIContainer(gobj.name, {{0,0},{1,1}});
	for (ComponentID compID : gobj.getAllComponents()) {
		auto compPtr = compReg.tryGet(compID);

		UIElementID id = createUIFromDefinition(compPtr->getUI());
		container->addElement(id);
	}

	UIElementID elID = instance().uiElements.add(std::unique_ptr<UIElement>(container));
	return elID;
}


glm::vec3 UIFactory::getColorForElementType(UIElementType type) {
	switch (type) {
		case UIElementType::Container: return {0.6f, 0.6f, 0.9f};
		case UIElementType::Button: return {0.5f, 0.8f, 0.5f};
		case UIElementType::ToggleButton: return {0.8f, 0.5f, 0.5f};
		case UIElementType::ExpansionPanel: return {0.5f, 0.5f, 0.8f};
		default: return {0.7f, 0.7f, 0.7f};
	}
}

UIElementID UIFactory::createUIForPrefab(PrefabID id, 
		Registry<GameObjectPrefab, PrefabID>& prefabReg,
		std::function<void(PrefabID)> onSelectCallback
		) {		
	GameObjectPrefab& prefab = prefabReg.get(id);

	UIPrefab* panel = new UIPrefab(prefab.name, {{0,0},{1,1}}, onSelectCallback, id);
	panel->setColor(getColorForElementType(UIElementType::Container));

	UIElementID elID = instance().uiElements.add(std::unique_ptr<UIElement>(panel));
	return elID;
}

/*
class UIFactory {
public:

	static UIFactory& instance() {
		static UIFactory factory;
		return factory;
	}

	UIFactory(const UIFactory&) = delete;
	UIFactory& operator=(const UIFactory&) = delete;

	static UIElement* getUIElement(UIElementID id) {
		return instance().uiElements.tryGet(id);
	}

	static UIElementID createUIFromDefinition(const UIDefinition& def) {
		glm::vec3 col = getColorForElementType(def.type);

		UIElement* el = nullptr;
		switch (def.type) {

			case UIElementType::Container: {
				el = new UIContainer(def.label, {{0,0},{1,1}});
				for (const UIDefinition& childDef : def.children) {
					el->addElement(createUIFromDefinition(childDef));
				}
				el->setColor(col);
			}
			case UIElementType::Button: {
				el = new UIButton(def.label, {{0,0},{1,1}}, def.onClickCallback);
				el->setColor(col);
			}

			case UIElementType::ToggleButton: {
				el = new UIButtonToggle(def.label, {{0,0},{1,1}}, def.onToggleCallback);
				el->setColor(col);
			}
			case UIElementType::ExpansionPanel: {
				el = new UIExpansionPanel(def.label, {{0,0},{1,1}});
				for (const UIDefinition& childDef : def.children) {
					el->addElement(createUIFromDefinition(childDef));
				}
				el->setColor(col);
			}
			case UIElementType::ReadOnlyField: {
				el = new UIReadOnlyField(def.label, {{0,0},{1,1}}, def.readOnlyValueCallback);
				el->setColor(col);
			}
			default: {
				el = new UIElement(def.label, {{0,0},{1,1}});
				el->setColor(col);
			}
		}

		if (el) {
			UIElementID id = instance().uiElements.add(std::unique_ptr<UIElement>(el));
			return id;
		}
		
	}

	static UIElementID createUIForGameObject(unsigned int id, Registry<GameObject, ObjectID>& reg) {
		GameObject& gobj = reg.get(id);

		UIContainer* container = new UIContainer(gobj.name, {{0,0},{1,1}});
		for (Component* comp : gobj.getAllComponents()) {
			container->addElement(createUIFromDefinition(comp->getUI()));
		}

		UIElementID elID = instance().uiElements.add(std::unique_ptr<UIElement>(container));
		return elID;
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
*/

#include "ui.h"

#include <cmath>
#include <memory>
#include <utility>

#include <GL/glut.h>
#include <GL/freeglut.h>

UIFactory& UIFactory::instance() {
	static UIFactory factory;
	return factory;
}

UIElement::UIElement(std::string label, const Rect& bounds)
: label(std::move(label)), bounds(bounds) {}

void UIElement::setColor(const glm::vec3& col) {
	color = col;
}

float UIElement::getPreferredHeightPx(const UIListLayout& layout) const {
	return layout.rowHeightPx;
}

void UIElement::setPixelBoundsFromParent(const Rect& parentPixelBounds) {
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

void UIElement::setPixelBoundsDirect(const Rect& absPixelBounds) {
	pixelBounds = absPixelBounds;
}

int UIElement::getHeightUnits() const {
	return 1;
}

void UIElement::update(glm::vec2) {}

void UIElement::onClick(std::tuple<glm::vec2, int, int>) {}

bool UIElement::checkHover(glm::vec2 mouse) const {
	return mouse.x >= pixelBounds.pos.x &&
	mouse.x <= pixelBounds.pos.x + pixelBounds.scale.x &&
	mouse.y >= pixelBounds.pos.y &&
	mouse.y <= pixelBounds.pos.y + pixelBounds.scale.y;
}

void UIElement::beginPixelRect(const Rect& r) {
	glViewport((int)r.pos.x, (int)r.pos.y, (int)r.scale.x, (int)r.scale.y);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glDisable(GL_TEXTURE_2D);
}

void UIElement::drawBox(const glm::vec3& col) {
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

void UIElement::drawLabelLeft(const std::string& text, float scaleX) {
	glTranslatef(-0.9f, -0.05f, 0.0f);
	float xs = scaleX == 1.0f ? scaleX : 5.0f;
	glScalef(0.001f * xs / 1.5f, 0.006f, 1.0f);
	for (char c : text) {
		glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
	}
}

void UIElement::render() {
	beginPixelRect(pixelBounds);
	drawBox(color);
	drawLabelLeft(label, bounds.scale.x);
}

Rect UIListLayout::contentRect(const Rect& outer, float headerHeightPx) const {
	return {
		{ outer.pos.x + paddingPx, outer.pos.y + paddingPx },
		{ outer.scale.x - 2.0f * paddingPx, outer.scale.y - headerHeightPx - 2.0f * paddingPx }
	};
}

int UIListLayout::estimateExtraRows(int elementCount) const {
	if (elementCount <= 1) {
		return (int)std::ceil((paddingPx * 2.0f) / rowHeightPx);
	}

	float extraPx = paddingPx * 2.0f + spacingPx * (elementCount - 1);
	return (int)std::ceil(extraPx / rowHeightPx);
}

void UIListLayout::layoutVertical(const Rect& contentBounds, std::vector<UIElementID>& elements) const {
	float currentY = contentBounds.pos.y + contentBounds.scale.y;

	int i = 0;
	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (!el) {
			continue;
		}

		float h = el->getPreferredHeightPx(*this);

		currentY -= h;
		el->setPixelBoundsDirect({
			{ contentBounds.pos.x, currentY },
			{ contentBounds.scale.x, h }
		});

		if (i + 1 < (int)elements.size()) {
			currentY -= spacingPx;
		}

		i++;
	}
}

UIPanel::UIPanel(std::string label, const Rect& bounds)
: UIElement(std::move(label), bounds) {}

UIContainer::UIContainer(std::string label, const Rect& bounds)
	: UIElement("", bounds),
	header(new UIPanel(std::move(label), {{0, 0}, {1, 1}})) {}

int UIContainer::getHeightUnits() const {
	int total = showHeader ? 1 : 0;

	for (auto& [id, ptr] : UIFactory::instance().uiElements.getAll()) {
		UIElement* el = ptr.get();
		if (!el) {
			continue;
		}
		total += el->getHeightUnits();
	}

	total += layout.estimateExtraRows((int)elements.size());
	return total;
}

float UIContainer::getPreferredHeightPx(const UIListLayout&) const {
	float total = showHeader ? layout.rowHeightPx : 0.0f;

	if (!elements.empty()) {
		total += layout.paddingPx * 2.0f;
		total += layout.spacingPx * ((int)elements.size() - 1);
	}

	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
			total += el->getPreferredHeightPx(layout);
		}
	}

	return total;
}

void UIContainer::addElement(UIElementID id) {
	elements.push_back(id);
}

void UIContainer::setColor(const glm::vec3& col) {
	color = col;
}

void UIContainer::update(glm::vec2 mouse) {
	layoutChildren();
	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
			el->update(mouse);
		}
	}
}

void UIContainer::onClick(std::tuple<glm::vec2, int, int> mouseClick) {
	layoutChildren();
	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
			el->onClick(mouseClick);
		}
	}
}

float UIContainer::getHeaderHeightPx() const {
	return showHeader ? layout.rowHeightPx : 0.0f;
}

Rect UIContainer::getHeaderBounds() const {
	return {
		{ pixelBounds.pos.x, pixelBounds.pos.y + pixelBounds.scale.y - getHeaderHeightPx() },
		{ pixelBounds.scale.x, getHeaderHeightPx() }
	};
}

Rect UIContainer::getContentBounds() const {
	return layout.contentRect(pixelBounds, getHeaderHeightPx());
}

void UIContainer::layoutChildren() {
	Rect content = getContentBounds();
	layout.layoutVertical(content, elements);
}

void UIContainer::render() {
	beginPixelRect(pixelBounds);
	drawBox(color);

	if (showHeader) {
		header->setPixelBoundsDirect(getHeaderBounds());
		header->render();
	}

	layoutChildren();
	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
			el->render();
		}
	}
}

UIExpansionPanel::UIExpansionPanel(std::string label, const Rect& bounds)
	: UIElement(std::move(label), bounds),
	header(new UIPanel(this->label, {{0, 0}, {1, 1}})),
	content(new UIContainer("", {{0, 0}, {1, 1}})) {
	content->showHeader = false;
	content->header->label = "";
	content->layout = layout;
}

void UIExpansionPanel::addElement(UIElementID id) {
	content->addElement(id);
}

float UIExpansionPanel::getPreferredHeightPx(const UIListLayout&) const {
	float total = layout.rowHeightPx;

	if (isExpanded) {
		total += content->getPreferredHeightPx(layout);
	}

	return total;
}

int UIExpansionPanel::getHeightUnits() const {
	if (!isExpanded) {
		return 1;
	}

	return 1 + content->getHeightUnits() - 1;
}

void UIExpansionPanel::setColor(const glm::vec3& col) {
	color = col;
	hoverColor = col - glm::vec3(0.2f, 0.2f, 0.2f);
	header->setColor(col);
	content->setColor(hoverColor);

	for (UIElementID id : content->elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
			el->setColor(col - glm::vec3(0.1f, 0.1f, 0.1f));
		}
	}
}

Rect UIExpansionPanel::getHeaderBounds() const {
	float headerHeight = layout.rowHeightPx;
	return {
		{ pixelBounds.pos.x, pixelBounds.pos.y + pixelBounds.scale.y - headerHeight },
		{ pixelBounds.scale.x, headerHeight }
	};
}

Rect UIExpansionPanel::getContentBounds() const {
	float headerHeight = layout.rowHeightPx;
	return {
		{ pixelBounds.pos.x, pixelBounds.pos.y },
		{ pixelBounds.scale.x, pixelBounds.scale.y - headerHeight }
	};
}

bool UIExpansionPanel::checkHover(glm::vec2 mouse) const {
	Rect hb = getHeaderBounds();
	return mouse.x >= hb.pos.x && mouse.x <= hb.pos.x + hb.scale.x &&
	mouse.y >= hb.pos.y && mouse.y <= hb.pos.y + hb.scale.y;
}

void UIExpansionPanel::update(glm::vec2 mouse) {
	isHovered = checkHover(mouse);
	header->setColor(isHovered ? hoverColor : color);

	if (isExpanded) {
		content->setPixelBoundsDirect(getContentBounds());
		content->layoutChildren();
		content->update(mouse);
	}
}

void UIExpansionPanel::onClick(std::tuple<glm::vec2, int, int> mouseClick) {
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

void UIExpansionPanel::render() {
	header->setPixelBoundsDirect(getHeaderBounds());
	header->render();

	if (!isExpanded) {
		return;
	}

	Rect contentBounds = getContentBounds();
	content->setPixelBoundsDirect(contentBounds);

	beginPixelRect(contentBounds);
	drawBox(content->color);
	content->layoutChildren();
	for (UIElementID id : content->elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
			el->render();
		}
	}
}

UIButton::UIButton(std::string label, const Rect& bounds, std::function<void()> cb)
	: UIElement(std::move(label), bounds),
	onClickCallback(std::move(cb)) {}

void UIButton::onClick(std::tuple<glm::vec2, int, int> mouseClick) {
	glm::vec2 pos = std::get<0>(mouseClick);
	int button = std::get<1>(mouseClick);
	int state = std::get<2>(mouseClick);

	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
		onClickCallback();
	}
}

UIReadOnlyField::UIReadOnlyField(
	std::string label,
	const Rect& bounds,
	std::function<std::string()> vp
) : UIElement(std::move(label), bounds),
	valueProvider(std::move(vp)) {}

void UIReadOnlyField::render() {
	beginPixelRect(pixelBounds);
	drawBox(color);

	std::string valueStr = valueProvider();
	drawLabelLeft(label + ": " + valueStr, bounds.scale.x);
}

UIButtonToggle::UIButtonToggle(
	std::string label,
	const Rect& bounds,
	std::function<void(bool)> cb
) : UIElement(std::move(label), bounds),
	onToggleCallback(std::move(cb)) {}

void UIButtonToggle::setColor(const glm::vec3& col) {
	offColor = col;
	onColor = col - glm::vec3(0.2f, 0.2f, 0.2f);
	color = toggled ? onColor : offColor;
}

void UIButtonToggle::update(glm::vec2) {
	color = toggled ? onColor : offColor;
}

void UIButtonToggle::onClick(std::tuple<glm::vec2, int, int> mouseClick) {
	glm::vec2 pos = std::get<0>(mouseClick);
	int button = std::get<1>(mouseClick);
	int state = std::get<2>(mouseClick);

	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
		toggled = !toggled;
		onToggleCallback(toggled);
	}
}

UIPrefab::UIPrefab(
	std::string label,
	const Rect& bounds,
	std::function<void(PrefabID)> cb,
	PrefabID prefabID
) : UIElement(std::move(label), bounds),
	prefabID(prefabID),
	onClickCallback(std::move(cb)) {}

void UIPrefab::update(glm::vec2) {
	color = selected ? onColor : offColor;
}

void UIPrefab::setColor(const glm::vec3& col) {
	color = col;
	offColor = col;
	onColor = col - glm::vec3(0.2f, 0.2f, 0.2f);
}

void UIPrefab::onClick(std::tuple<glm::vec2, int, int> mouseClick) {
	glm::vec2 pos = std::get<0>(mouseClick);
	int button = std::get<1>(mouseClick);
	int state = std::get<2>(mouseClick);

	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && checkHover(pos)) {
		selected = !selected;
		onClickCallback(prefabID);
	}
}

UIElement* UIFactory::getUIElement(UIElementID id) {
	return instance().uiElements.tryGet(id);
}

UIElementID UIFactory::createUIElement(UIElementType type) {
	switch (type) {
		case UIElementType::Container:
			return instance().uiElements.add(
				std::make_unique<UIContainer>("Container", Rect{{0,0},{1,1}})
			);
		case UIElementType::Button:
			return instance().uiElements.add(
				std::make_unique<UIButton>("Button", Rect{{0,0},{1,1}}, [] {})
			);
		case UIElementType::ToggleButton:
			return instance().uiElements.add(
				std::make_unique<UIButtonToggle>("Toggle", Rect{{0,0},{1,1}}, [](bool) {})
			);
		case UIElementType::ExpansionPanel:
			return instance().uiElements.add(
				std::make_unique<UIExpansionPanel>("Panel", Rect{{0,0},{1,1}})
			);
		case UIElementType::ReadOnlyField:
			return instance().uiElements.add(
				std::make_unique<UIReadOnlyField>("Field", Rect{{0,0},{1,1}}, [] { return std::string{}; })
			);
		default:
			return instance().uiElements.add(
				std::make_unique<UIElement>("Element", Rect{{0,0},{1,1}})
			);
	}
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

			UIElement* el = getUIElement(elID);
			el->setColor(col);
			break;
		}
	}

	return elID;
}

UIElementID UIFactory::createUIForGameObject(
	unsigned int id,
	Registry<GameObject, ObjectID>& gobjReg,
	Registry<Component, ComponentID>& compReg
) {
	GameObject& gobj = gobjReg.get(id);

	UIContainer* container = new UIContainer(gobj.name, {{0,0},{1,1}});
	for (ComponentID compID : gobj.getAllComponents()) {
		auto* compPtr = compReg.tryGet(compID);
		if (!compPtr) {
			continue;
		}

		UIElementID uiID = createUIFromDefinition(compPtr->getUI());
		container->addElement(uiID);
	}

	UIElementID elID = instance().uiElements.add(std::unique_ptr<UIElement>(container));
	return elID;
}

UIElementID UIFactory::createUIForPrefab(
	PrefabID id,
	Registry<GameObjectPrefab, PrefabID>& prefabReg,
	std::function<void(PrefabID)> onSelectCallback
) {
	GameObjectPrefab& prefab = prefabReg.get(id);

	UIPrefab* panel = new UIPrefab(prefab.name, {{0,0},{1,1}}, onSelectCallback, id);
	panel->setColor(getColorForElementType(UIElementType::Container));

	UIElementID elID = instance().uiElements.add(std::unique_ptr<UIElement>(panel));
	return elID;
}

glm::vec3 UIFactory::getColorForElementType(UIElementType type) {
	switch (type) {
		case UIElementType::Container:      return {0.6f, 0.6f, 0.9f};
		case UIElementType::Button:         return {0.5f, 0.8f, 0.5f};
		case UIElementType::ToggleButton:   return {0.8f, 0.5f, 0.5f};
		case UIElementType::ExpansionPanel: return {0.5f, 0.5f, 0.8f};
		default:                            return {0.7f, 0.7f, 0.7f};
	}
}

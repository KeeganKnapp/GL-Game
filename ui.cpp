#include "ui.h"

#include <cmath>
#include <iostream>
#include <memory>
#include <utility>

#include <GL/glut.h>
#include <GL/freeglut.h>

#include "Input/InputManager.h"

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

void UIElement::update(InputManager& inputManager) {}

std::optional<UIElementID> UIElement::onClick(InputManager& inputManager, UIElementID thisID) {
	return {};
}

bool UIElement::checkHover(InputManager& inputManager) const {
	int px = inputManager.mouseX;
	int py = inputManager.mouseY;


	return px >= pixelBounds.pos.x &&
	px <= pixelBounds.pos.x + pixelBounds.scale.x &&
	py >= pixelBounds.pos.y &&
	py <= pixelBounds.pos.y + pixelBounds.scale.y;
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

UIContainer::UIContainer(std::string label, const Rect& bounds, UIElementID headerID)
	: UIElement("", bounds), headerID(headerID)
{	
	header = UIFactory::instance().getUIElement(headerID);
}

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

float UIContainer::getPreferredHeightPx(const UIListLayout& layout) const {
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

void UIContainer::update(InputManager& inputManager) {
	layoutChildren();
	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
			el->update(inputManager);
		}
	}
}

std::optional<UIElementID> UIContainer::onClick(InputManager& inputManager, UIElementID thisID) {
	layoutChildren();

	if(checkHover(inputManager)) {
		std::optional<UIElementID> elID;
		for (UIElementID id : elements) {
			UIElement* el = UIFactory::getUIElement(id);
			if (el) {
				elID = el->onClick(inputManager, id);	

				if(elID) return elID;
			}
		}
	}

	return {};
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

UIExpansionPanel::UIExpansionPanel(std::string label, const Rect& bounds, UIElementID headerID, UIElementID contentID)
	: UIElement(std::move(label), bounds), headerID(headerID), contentID(contentID) {


	header = UIFactory::instance().getUIElement(headerID);
	content = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(contentID));
	content->layout = layout;
}

void UIExpansionPanel::addElement(UIElementID id) {
	content->addElement(id);
}

float UIExpansionPanel::getPreferredHeightPx(const UIListLayout&) const {
	float total = layout.rowHeightPx;

	if (isExpanded) {
		if(content)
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

bool UIExpansionPanel::checkHover(InputManager& inputManager) const {
	int px = inputManager.mouseX;
	int py = inputManager.mouseY;

	Rect hb = getHeaderBounds();
	return px >= hb.pos.x && px <= hb.pos.x + hb.scale.x &&
	py >= hb.pos.y && py <= hb.pos.y + hb.scale.y;
}

void UIExpansionPanel::update(InputManager& inputManager) {
	isHovered = checkHover(inputManager);
	header->setColor(isHovered ? hoverColor : color);

	if (isExpanded) {
		content->setPixelBoundsDirect(getContentBounds());
		content->layoutChildren();
		content->update(inputManager);
	}
}

std::optional<UIElementID> UIExpansionPanel::onClick(InputManager& inputManager, UIElementID thisID) {

	if (inputManager.wasMouseButtonDown(GLUT_LEFT_BUTTON) && checkHover(inputManager) ) {
		isExpanded = !isExpanded;
	}

	if (isExpanded) {
		content->setPixelBoundsDirect(getContentBounds());
		content->layoutChildren();
		return content->onClick(inputManager, contentID);
	}

	return {};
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

std::optional<UIElementID> UIButton::onClick(InputManager& inputManager, UIElementID thisID) {

	if (inputManager.wasMouseButtonDown(GLUT_LEFT_BUTTON) && checkHover(inputManager)) {
		std::cout << "Button Clicked" << std::endl;
		onClickCallback();
		return thisID;
	}

	return {};
}



UIValueButton::UIValueButton(std::string label, const Rect& bounds) : UIElement(std::move(label), bounds) {}

std::optional<UIElementID> UIValueButton::onClick(InputManager& inputManager, UIElementID thisID) {

	if (inputManager.wasMouseButtonDown(GLUT_LEFT_BUTTON) && checkHover(inputManager)) {
		return thisID;
	}

	return {};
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


UIReadWriteField::UIReadWriteField(std::string label, const Rect& bounds) : 
	UIElement(std::move(label), bounds) {
}


void UIReadWriteField::render() {
	beginPixelRect(pixelBounds);
	drawBox(color);

	if(!selected) {
		std::string valueStr = valueProvider();
		UIElement::drawLabelLeft(label + ": " + valueStr, bounds.scale.x);
	}
	if(selected)
		drawLabelLeft(label + ": " + text, bounds.scale.x, caretIndex);
}

std::optional<UIElementID> UIReadWriteField::onClick(InputManager& inputManager, UIElementID thisID)  {
	if(inputManager.wasMouseButtonDown(GLUT_LEFT_BUTTON)) {
		if(checkHover(inputManager)) {
			selected = true;
			inputManager.setTextEdit(this);
			text = valueProvider();
			caretIndex = text.length();
			return thisID;
		}
	}
	return {};
}


void UIReadWriteField::update(InputManager& inputManager) {
	selected = (inputManager.getTextEdit() == this);

	if(selected)
		color = selectedColor;
	else if(checkHover(inputManager))
		color = hoverColor;
	else
		color = nonHoverColor;
}

void UIReadWriteField::insertChar(char c) {
	std::cout << "Inserting char: " << c << std::endl;
	text.insert(text.begin() + caretIndex, c);
	std::cout << "New text: " << text << std::endl;
	caretIndex++;
}

void UIReadWriteField::backspace() {
	if(caretIndex == 0) return;
	text.erase(text.begin() + caretIndex - 1);
	caretIndex--;
}

void UIReadWriteField::escape() {
	selected = false;
	text.clear();
}

void UIReadWriteField::enter() {
	selected = false;
	valueSetter(text);
	text.clear();
}

void UIReadWriteField::moveCaretLeft() {
	if(caretIndex > 0) caretIndex--;
}

void UIReadWriteField::moveCaretRight() {
	if(caretIndex < text.size()) caretIndex++;
}

void UIReadWriteField::drawLabelLeft(const std::string& text, float scaleX, int caretIndex) {
	glPushMatrix();

	glTranslatef(-0.9f, -0.05f, 0.0f);
	float xs = scaleX == 1.0f ? scaleX : 5.0f;
	glScalef(0.001f * xs / 1.5f, 0.006f, 1.0f);

	float caretX = 0.0f;
	float totalWidth = 0.0f;
	size_t i = 0;

	for(char c : text) {
		if(i < caretIndex) {
			totalWidth += glutStrokeWidth(GLUT_STROKE_ROMAN, c);
			caretX += glutStrokeWidth(GLUT_STROKE_ROMAN, c);
		}


		glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
		i++;
	}

	if(selected) {
		glBegin(GL_LINES);
		glVertex2f(caretX - totalWidth, -100.0f);
		glVertex2f(caretX - totalWidth, 100.0f);
		glEnd();
	}

	glPopMatrix();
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

void UIButtonToggle::update(InputManager& inputManager) {
	color = toggled ? onColor : offColor;
}

std::optional<UIElementID> UIButtonToggle::onClick(InputManager& inputManager, UIElementID thisID) {

	if (inputManager.wasMouseButtonDown(GLUT_LEFT_BUTTON) && checkHover(inputManager)) {
		onToggleCallback(!toggled);
		toggled = !toggled;
		return thisID;
	}
	
	return {};
}

UIPrefab::UIPrefab(
	std::string label,
	const Rect& bounds,
	std::function<void(PrefabID)> cb,
	PrefabID prefabID
) : UIElement(std::move(label), bounds),
	prefabID(prefabID),
	onClickCallback(std::move(cb)) {}

void UIPrefab::update(InputManager& inputManager) {
	color = selected ? onColor : offColor;
}

void UIPrefab::setColor(const glm::vec3& col) {
	color = col;
	offColor = col;
	onColor = col - glm::vec3(0.2f, 0.2f, 0.2f);
}

std::optional<UIElementID> UIPrefab::onClick(InputManager& inputManager, UIElementID thisID) {

	if (inputManager.wasMouseButtonDown(GLUT_LEFT_BUTTON) && checkHover(inputManager)) {
		selected = !selected;
		onClickCallback(prefabID);
		return thisID;
	}
	
	return {};
}

UIElement* UIFactory::getUIElement(UIElementID id) {
	return instance().uiElements.tryGet(id);
}

UIElementID UIFactory::createUIElement(UIElementType type, std::string name) {
	switch (type) {
		case UIElementType::Container: {
			UIElementID containerHeaderID = instance().uiElements.add(
				std::make_unique<UIElement>(name, Rect{{0,0},{1,1}})
			);

			return instance().uiElements.add(
				std::make_unique<UIContainer>(name, Rect{{0,0},{1,1}}, containerHeaderID)
			);

			break;
		}
		case UIElementType::Button: {
			return instance().uiElements.add(
				std::make_unique<UIButton>(name, Rect{{0,0},{1,1}}, [] {})
			);

			break;
		}
		case UIElementType::ToggleButton: {
			return instance().uiElements.add(
				std::make_unique<UIButtonToggle>(name, Rect{{0,0},{1,1}}, [](bool) {})
			);

			break;
		}
		case UIElementType::ExpansionPanel: {

			UIElementID headerID = instance().uiElements.add(
				std::make_unique<UIElement>(name, Rect{{0,0},{1,1}})
			);


			UIElementID contentHeaderID = instance().uiElements.add(
				std::make_unique<UIElement>(name, Rect{{0,0},{1,1}})
			);

			UIElementID contentID = instance().uiElements.add(
				std::make_unique<UIContainer>(name, Rect{{0,0},{1,1}}, contentHeaderID)
			);

			UIContainer* content = dynamic_cast<UIContainer*>(instance().getUIElement(contentID));

			content->showHeader = false;
			content->header->label = "";

			return instance().uiElements.add(
				std::make_unique<UIExpansionPanel>(name, Rect{{0,0},{1,1}}, headerID, contentID)
			);

			break;
		}
		case UIElementType::ReadOnlyField: {
			return instance().uiElements.add(
				std::make_unique<UIReadOnlyField>(name, Rect{{0,0},{1,1}}, [] { return std::string{}; })
			);

			break;
		}
		case UIElementType::ValueButton: {
			return instance().uiElements.add(
				std::make_unique<UIValueButton>(name, Rect{{0,0},{1,1}})
			);
			break;
		}
		case UIElementType::ReadWriteField: {
			return instance().uiElements.add(
				std::make_unique<UIReadWriteField>(name, Rect{{0,0},{1,1}})
			);
			break;
		}
		default: {
			return instance().uiElements.add(
				std::make_unique<UIElement>(name, Rect{{0,0},{1,1}})
			);
		}
	}
}

UIElementID UIFactory::createUIFromDefinition(const UIDefinition& def) {
	glm::vec3 col = getColorForElementType(def.type);

	UIElementID elID = instance().createUIElement(def.type, def.label);
	UIElement* el = instance().getUIElement(elID);
	switch (def.type) {
		case UIElementType::Container: {
			UIContainer* container = dynamic_cast<UIContainer*>(el);
			container->setColor(col);

			if(def.children) {
				for (const UIDefinition& childDef : *def.children) {
					container->addElement(createUIFromDefinition(childDef));
				}
			}	
			break;
		}

		case UIElementType::Button: {
			UIButton* button = dynamic_cast<UIButton*>(el);
			button->setColor(col);
			
			if(def.onClickCallback)
				button->onClickCallback = *def.onClickCallback;

			break;
		}

		case UIElementType::ToggleButton: {
			UIButtonToggle* toggle = dynamic_cast<UIButtonToggle*>(el);

			if(def.onToggleCallback)
				toggle->onToggleCallback = *def.onToggleCallback;

			toggle->setColor(col);
			break;
		}

		case UIElementType::ExpansionPanel: {

			UIExpansionPanel* expansionPanel = dynamic_cast<UIExpansionPanel*>(el);

			if(def.children) {
				for (const UIDefinition& childDef : *def.children) {
					expansionPanel->addElement(createUIFromDefinition(childDef));
				}
			}
			expansionPanel->setColor(col);
			break;
		}

		case UIElementType::ReadOnlyField: {
			UIReadOnlyField* readOnly = dynamic_cast<UIReadOnlyField*>(el);

			if(def.readOnlyValueCallback)
				readOnly->valueProvider = *def.readOnlyValueCallback;

			readOnly->setColor(col);
			break;
		}

		case UIElementType::ValueButton: {
			UIValueButton* valueButton = dynamic_cast<UIValueButton*>(el);

			if(def.value)
				valueButton->value = *def.value;
			break;

		}
		case UIElementType::ReadWriteField: {
			UIReadWriteField* readWriteField = dynamic_cast<UIReadWriteField*>(el);

			if(def.writeValueCallback)
				readWriteField->valueSetter = *def.writeValueCallback;
			if(def.readOnlyValueCallback)
				readWriteField->valueProvider = *def.readOnlyValueCallback;

		}
		default: {
			el->setColor(col);
			break;
		}
	}

	return elID;
}

UIElementID UIFactory::createUIForGameObject(
	unsigned int id,
	Scene& scene
) {
	GameObject* gobj = scene.getGameObject(id);

	UIElementID containerID = instance().createUIFromDefinition({
		UIElementType::Container,
		gobj->name
	});

	UIContainer* container = dynamic_cast<UIContainer*>(instance().getUIElement(containerID));

	for (ComponentID compID : gobj->getAllComponents()) {
		auto* compPtr = scene.getComponent(compID);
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


void UIFactory::removeUIElement(UIElementID id) {
	instance().uiElements.remove(id);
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

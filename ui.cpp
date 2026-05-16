#include "ui.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <utility>

#include <GL/glut.h>
#include <GL/freeglut.h>

#include "Input/InputManager.h"


float strokeTextWidth(const std::string& text) {
	float width = 0.0f;
	for (unsigned char c : text) {
		width += glutStrokeWidth(GLUT_STROKE_ROMAN, c);
	}
	return width;
}



float elementTextScaleY(const Rect& pixelBounds) {
	return std::clamp(pixelBounds.scale.y * 0.0048f, 0.0028f, 0.0084f);
}

float caretTextScaleX(const Rect& pixelBounds) {
	return std::clamp(pixelBounds.scale.x * 0.0008f, 0.0007f, 0.0040f);
}

float readableTextScaleX(const Rect& pixelBounds, const std::string& text, float scaleY) {
	float widthUnits = std::max(1.0f, strokeTextWidth(text));


	float leftPadPx = 10.0f;
	float rightPadPx = 10.0f;
	float availableWidthPx = std::max(8.0f, pixelBounds.scale.x - leftPadPx - rightPadPx);


	float ndcPerPxX = 2.0f / std::max(1.0f, pixelBounds.scale.x);
	float maxScaleXFromWidth = (availableWidthPx * ndcPerPxX) / widthUnits;



	float preferred = scaleY * 0.17f;
	float minimum = preferred * 0.7f;

	return std::clamp(maxScaleXFromWidth, minimum, preferred);
}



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

void UIElement::relayout(const Rect& parentPixelBounds) {
	setPixelBoundsFromParent(parentPixelBounds);
}

void UIElement::drawLabelLeft(const std::string& text, float scaleX) {
	glPushMatrix();

	float scaleY = elementTextScaleY(pixelBounds);
	float scaleXResolved = readableTextScaleX(pixelBounds, text, scaleY);

	float leftPadPx = 10.0f;
	float xOffset = -1.0f + (2.0f * leftPadPx / std::max(1.0f, pixelBounds.scale.x));
	glTranslatef(xOffset, -0.08f, 0.0f);
	glScalef(scaleXResolved, scaleY, 1.0f);

	for (char c : text) {
		glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
	}

	glPopMatrix();
}

void UIElement::render() {
	beginPixelRect(pixelBounds);
	drawBox(color);
	drawLabelLeft(label, bounds.scale.x);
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

Rect UIListLayout::contentRectVertical(const Rect& outer, float headerHeightPx) const {
	return {
		{ outer.pos.x + paddingPx, outer.pos.y + paddingPx },
		{ outer.scale.x - 2.0f * paddingPx, outer.scale.y - headerHeightPx - 2.0f * paddingPx }
	};
}

Rect UIListLayout::contentRectHorizontal(const Rect& outer, float headerWidthPx) const {
	return {
		{ outer.pos.x + headerWidthPx + paddingPx, outer.pos.y + paddingPx },
		{ outer.scale.x - headerWidthPx - 2.0f * paddingPx, outer.scale.y - 2.0f * paddingPx }
	};
}

int UIListLayout::estimateExtraColumns(int elementCount) const {
	if (elementCount <= 1) {
		return (int)std::ceil((paddingPx * 2.0f) / rowHeightPx);
	}

	float extraPx = paddingPx * 2.0f + spacingPx * (elementCount - 1);
	return (int)std::ceil(extraPx / rowHeightPx);
}

void UIListLayout::layoutHorizontal(const Rect& contentBounds, std::vector<UIElementID>& elements) const {
	if (elements.empty()) {
		return;
	}

	float totalSpacing = spacingPx * std::max(0, (int)elements.size() - 1);
	float usableWidth = std::max(0.0f, contentBounds.scale.x - totalSpacing);
	float eachWidth = usableWidth / std::max(6.0f, (float)elements.size());

	float currentX = contentBounds.pos.x;

	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (!el) {
			continue;
		}

		el->setPixelBoundsDirect({
			{ currentX, contentBounds.pos.y },
			{ eachWidth, contentBounds.scale.y }
		});

		currentX += eachWidth + spacingPx;
	}
}

UIPanel::UIPanel(std::string label, const Rect& bounds)
: UIElement(std::move(label), bounds) {}

UIContainer::UIContainer(std::string label, const Rect& bounds, UIElementID headerID)
: UIElement("", bounds), headerID(headerID)
{
	UIElement* header = UIFactory::getUIElement(headerID);
	header = UIFactory::instance().getUIElement(headerID);
}

int UIContainer::getHeightUnits() const {
	if (flowDirection == UIFlowDirection::Horizontal) {
		int maxUnits = showHeader ? 1 : 0;

		for (UIElementID id : elements) {
			UIElement* el = UIFactory::getUIElement(id);
			if (!el) {
				continue;
			}
			maxUnits = std::max(maxUnits, el->getHeightUnits());
		}

		return maxUnits;
	}

	int total = showHeader ? 1 : 0;

	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (!el) {
			continue;
		}
		total += el->getHeightUnits();
	}

	total += layout.estimateExtraRows((int)elements.size());
	return total;
}

float UIContainer::getPreferredHeightPx(const UIListLayout& layout) const {
	if (flowDirection == UIFlowDirection::Horizontal) {
		float maxHeight = 0.0f;

		for (UIElementID id : elements) {
			UIElement* el = UIFactory::getUIElement(id);
			if (el) {
				maxHeight = std::max(maxHeight, el->getPreferredHeightPx(layout));
			}
		}

		float minContentHeight = maxHeight > 0.0f ? maxHeight : layout.rowHeightPx;
		return std::max(minContentHeight + layout.paddingPx * 2.0f, layout.rowHeightPx + layout.paddingPx * 2.0f);
	}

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

void UIContainer::relayout(const Rect& parentPixelBounds) {
	setPixelBoundsFromParent(parentPixelBounds);
	layoutChildren();

	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
		}
	}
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

	/*if (!checkHover(inputManager)) {
	for (UIElementID id : elements) {
	    UIElement* el = UIFactory::getUIElement(id);
	    UIExpansionPanel* expansion = dynamic_cast<UIExpansionPanel*>(el);
	    if (expansion && expansion->isExpanded && expansion->expandRight) {
		std::optional<UIElementID> elID = expansion->onClick(inputManager, id);
		if (elID) {
		    return elID;
		}
	    }
	}
	return {};
    }
    */

	std::optional<UIElementID> elID;
	for (UIElementID id : elements) {
		UIElement* el = UIFactory::getUIElement(id);
		if (el) {
			elID = el->onClick(inputManager, id);

			if (elID) return elID;
		}
	}

	return {};
}

void UIContainer::setVerticalLayout() {
	flowDirection = UIFlowDirection::Vertical;
}

void UIContainer::setHorizontalLayout() {
	flowDirection = UIFlowDirection::Horizontal;
}


float UIContainer::getHeaderHeightPx() const {
	return showHeader ? layout.rowHeightPx : 0.0f;
}


float UIContainer::getHeaderWidthPx() const {
	return showHeader ? layout.headerExtentPx : 0.0f;
}

Rect UIContainer::getHeaderBounds() const {
	if (!showHeader) {
		return { pixelBounds.pos, {0.0f, 0.0f} };
	}

	if (flowDirection == UIFlowDirection::Vertical) {
		float h = getHeaderHeightPx();
		return {
			{ pixelBounds.pos.x, pixelBounds.pos.y + pixelBounds.scale.y - h },
			{ pixelBounds.scale.x, h }
		};
	}

	float w = getHeaderWidthPx();
	return {
		{ pixelBounds.pos.x, pixelBounds.pos.y },
		{ w, pixelBounds.scale.y }
	};
}

Rect UIContainer::getContentBounds() const {
	if (flowDirection == UIFlowDirection::Vertical) {
		return layout.contentRectVertical(pixelBounds, getHeaderHeightPx());
	}

	return layout.contentRectHorizontal(pixelBounds, getHeaderWidthPx());
}

void UIContainer::layoutChildren() {
	Rect content = getContentBounds();

	if (flowDirection == UIFlowDirection::Vertical) {
		layout.layoutVertical(content, elements);
	} else {
		layout.layoutHorizontal(content, elements);
	}
}

void UIContainer::render() {
	beginPixelRect(pixelBounds);
	drawBox(color);

	if (showHeader) {
		UIElement* header = UIFactory::getUIElement(headerID);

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
	UIContainer* content = dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID));
	UIElement* header = UIFactory::getUIElement(contentID);

	content->layout = layout;
}

void UIExpansionPanel::addElement(UIElementID id) {
	dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID))->addElement(id);
}

float UIExpansionPanel::getPreferredHeightPx(const UIListLayout&) const {
	float total = layout.rowHeightPx;

	if (expandRight) {
		return total;
	}

	if (isExpanded) {
		UIContainer* content = dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID));
		if (content)
			total += UIFactory::getUIElement(contentID)->getPreferredHeightPx(layout);
	}

	return total;
}

int UIExpansionPanel::getHeightUnits() const {
	if (!isExpanded || expandRight) {
		return 1;
	}

	

	return 1 + UIFactory::getUIElement(contentID)->getHeightUnits() - 1;
}

void UIExpansionPanel::setColor(const glm::vec3& col) {
	UIContainer* content = dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID));
	UIElement* header = UIFactory::getUIElement(headerID);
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

	UIContainer* content = dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID));

	if (expandRight && content) {
		float contentWidth = std::max(pixelBounds.scale.x, layout.headerExtentPx);

		if (!content->elements.empty()) {
			contentWidth = std::max(contentWidth, pixelBounds.scale.x * 2.0f);
		}

		float contentHeight = content->getPreferredHeightPx(layout);

		return {
			{ pixelBounds.pos.x + pixelBounds.scale.x, pixelBounds.pos.y + pixelBounds.scale.y - contentHeight },
			{ contentWidth, contentHeight }
		};
	}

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
	UIContainer* content = dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID));
	UIElement* header = UIFactory::getUIElement(headerID);
	isHovered = checkHover(inputManager);
	header->setColor(isHovered ? hoverColor : color);

	if (isExpanded) {
		content->setPixelBoundsDirect(getContentBounds());
		content->layoutChildren();
		content->update(inputManager);
	}
}

std::optional<UIElementID> UIExpansionPanel::onClick(InputManager& inputManager, UIElementID thisID) {
	UIContainer* content = dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID));
	UIElement* header = UIFactory::getUIElement(headerID);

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
	UIContainer* content = dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID));
	UIElement* header = UIFactory::getUIElement(headerID);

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

	if (!selected) {
		std::string valueStr = valueProvider();
		UIElement::drawLabelLeft(label + ": " + valueStr, bounds.scale.x);
	}
	if (selected)
		drawLabelLeft(label + ": " + text, bounds.scale.x, caretIndex);
}

std::optional<UIElementID> UIReadWriteField::onClick(InputManager& inputManager, UIElementID thisID)  {
	if (inputManager.wasMouseButtonDown(GLUT_LEFT_BUTTON)) {
		if (checkHover(inputManager)) {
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

	if (selected)
		color = selectedColor;
	else if (checkHover(inputManager))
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
	if (caretIndex == 0) return;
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
	if (caretIndex > 0) caretIndex--;
}

void UIReadWriteField::moveCaretRight() {
	if (caretIndex < text.size()) caretIndex++;
}

void UIReadWriteField::drawLabelLeft(const std::string& text, float scaleX, int caretIndex) {
	glPushMatrix();

	float scaleY = elementTextScaleY(pixelBounds);
	float scaleXResolved = readableTextScaleX(pixelBounds, text, scaleY);

	float leftPadPx = 10.0f;
	float xOffset = -1.0f + (2.0f * leftPadPx / std::max(1.0f, pixelBounds.scale.x));


	glTranslatef(xOffset, -0.08f, 0.0f);
	float xs = caretTextScaleX(pixelBounds);
	glScalef(scaleXResolved, scaleY, 1.0f);

	float caretX = 0.0f;
	float totalWidth = 0.0f;
	size_t i = 0;

	for (char c : text) {
		float glyphWidth = glutStrokeWidth(GLUT_STROKE_ROMAN, c);
		if (i < (size_t)caretIndex) {
			totalWidth += glyphWidth;
			caretX += glyphWidth;
		}

		glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
		i++;
	}

	if (selected) {
		glBegin(GL_LINES);
		glVertex2f(caretX - totalWidth, -100.0f);
		glVertex2f(caretX - totalWidth, 100.0f);
		glEnd();
	}

	glPopMatrix();
}


/*
    glPushMatrix();

    float scaleY = elementTextScaleY(pixelBounds);
    float scaleXResolved = readableTextScaleX(pixelBounds, text, scaleY);

    float leftPadPx = 8.0f;
    float xOffset = -1.0f + (2.0f * leftPadPx / std::max(1.0f, pixelBounds.scale.x));
    glTranslatef(xOffset, -0.08f, 0.0f);
    glScalef(scaleXResolved, scaleY, 1.0f);

    for (char c : text) {
	glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
    }

    glPopMatrix();

*/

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

			UIContainer* content = dynamic_cast<UIContainer*>(UIFactory::getUIElement(contentID));
			UIElement* contentHeader = UIFactory::getUIElement(contentHeaderID);

			content->showHeader = false;
			contentHeader->label = "";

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

			if (def.children) {
				for (const UIDefinition& childDef : *def.children) {
					container->addElement(createUIFromDefinition(childDef));
				}
			}
			break;
		}

		case UIElementType::Button: {
			UIButton* button = dynamic_cast<UIButton*>(el);
			button->setColor(col);

			if (def.onClickCallback)
				button->onClickCallback = *def.onClickCallback;

			break;
		}

		case UIElementType::ToggleButton: {
			UIButtonToggle* toggle = dynamic_cast<UIButtonToggle*>(el);

			if (def.onToggleCallback)
				toggle->onToggleCallback = *def.onToggleCallback;

			toggle->setColor(col);
			break;
		}

		case UIElementType::ExpansionPanel: {

			UIExpansionPanel* expansionPanel = dynamic_cast<UIExpansionPanel*>(el);

			if (def.children) {
				for (const UIDefinition& childDef : *def.children) {
					expansionPanel->addElement(createUIFromDefinition(childDef));
				}
			}

			if (def.expandRight) {
				expansionPanel->expandRight = *def.expandRight;
			}

			expansionPanel->setColor(col);
			break;
		}

		case UIElementType::ReadOnlyField: {
			UIReadOnlyField* readOnly = dynamic_cast<UIReadOnlyField*>(el);

			if (def.readOnlyValueCallback)
				readOnly->valueProvider = *def.readOnlyValueCallback;

			readOnly->setColor(col);
			break;
		}

		case UIElementType::ValueButton: {
			UIValueButton* valueButton = dynamic_cast<UIValueButton*>(el);

			if (def.value)
				valueButton->value = *def.value;
			break;

		}
		case UIElementType::ReadWriteField: {
			UIReadWriteField* readWriteField = dynamic_cast<UIReadWriteField*>(el);

			if (def.writeValueCallback)
				readWriteField->valueSetter = *def.writeValueCallback;
			if (def.readOnlyValueCallback)
				readWriteField->valueProvider = *def.readOnlyValueCallback;

		}
		default: {
			el->setColor(col);
			break;
		}
	}

	return elID;
}


UIElementID UIFactory::createUIForHierarchy(ObjectID id, Scene& scene) {
	GameObject* gobj = scene.tryGetGameObject(id);

	if(!gobj) {
		std::cout << "[GameWindow] No gameobject to create Hierarchy UI" << std::endl;
		return 0;
	}

	UIDefinition uidef = {
		UIElementType::ValueButton,
		gobj->name,
		id
	};

	return UIFactory::createUIFromDefinition(uidef);

}

UIElementID UIFactory::createUIForGameObject(
	ObjectID id,
	Scene& scene
) {
	GameObject* gobj = scene.tryGetGameObject(id);

	if(!gobj) {
		std::cout << "[UIFactory] failed creating game object ui, object does not exist \n";
		return 0;
	}

	UIElementID containerID = instance().createUIFromDefinition({
		UIElementType::Container,
		gobj->name
	});

	UIContainer* container = dynamic_cast<UIContainer*>(instance().getUIElement(containerID));

	for (ComponentID compID : gobj->getAllComponents()) {
		auto* compPtr = scene.tryGetComponent(compID);
		if (!compPtr) {
			continue;
		}

		UIElementID uiID = createUIFromDefinition(compPtr->getUI());
		container->addElement(uiID);
	}

	return containerID;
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


void UIFactory::queueForRemoval(UIElementID id) {
	instance().toRemove.push_back(id);
}

void UIFactory::removeQueuedElements() {
	for(UIElementID id : instance().toRemove) {
		instance().uiElements.remove(id);	
	}
	instance().toRemove.clear();
}


static void queueForRemoval(UIElementID id);

glm::vec3 UIFactory::getColorForElementType(UIElementType type) {
	switch (type) {
		case UIElementType::Container:      return {0.6f, 0.6f, 0.9f};
		case UIElementType::Button:         return {0.5f, 0.8f, 0.5f};
		case UIElementType::ToggleButton:   return {0.8f, 0.5f, 0.5f};
		case UIElementType::ExpansionPanel: return {0.5f, 0.5f, 0.8f};
		default:                            return {0.7f, 0.7f, 0.7f};
	}
}

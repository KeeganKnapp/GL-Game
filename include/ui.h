#pragma once

#include <GL/freeglut_std.h>
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

#include <glm/glm.hpp>

#include "ui-bridge.h"
#include "registry.h"
#include "Engine/Component.h"
#include "Engine/GameObject.h"
#include "Editor/GameObjectPrefab.h"
#include "Input/InputManager.h"

class GameObject;
class UIListLayout;
class UIElement;
class Scene;
class InputManager;

enum class UIFlowDirection {
	Vertical,
	Horizontal
};

struct Rect {
	glm::vec2 pos;
	glm::vec2 scale;
};

class UIFactory {
public:
	Registry<UIElement, UIElementID> uiElements;

	static UIFactory& instance();

	std::vector<UIElementID> toRemove;

	UIFactory(const UIFactory&) = delete;
	UIFactory& operator=(const UIFactory&) = delete;

	static UIElement* getUIElement(UIElementID id);
	static UIElementID createUIFromDefinition(const UIDefinition& def);
	static UIElementID createUIForGameObject(
		unsigned int id,
		Scene& scene
	);
	static UIElementID createUIForHierarchy(ObjectID, Scene&);
	static UIElementID createUIForPrefab(
		unsigned int id,
		Registry<GameObjectPrefab, PrefabID>& prefabReg,
		std::function<void(PrefabID)> onSelectCallback
	);
	static void queueForRemoval(UIElementID id);
	static void removeQueuedElements();
	static glm::vec3 getColorForElementType(UIElementType type);

private:
	static UIElementID createUIElement(UIElementType type, std::string name);


	UIFactory() = default;
};

class UIElement {
public:
	std::string label;
	Rect bounds;
	Rect pixelBounds;
	glm::vec3 color{0.5f, 0.5f, 0.5f};
	bool draggable = false;

	UIElement(std::string label, const Rect& bounds);
	virtual ~UIElement() = default;

	virtual void setColor(const glm::vec3& col);
	virtual float getPreferredHeightPx(const UIListLayout& layout) const;
	virtual void setPixelBoundsFromParent(const Rect& parentPixelBounds);
	virtual void setPixelBoundsDirect(const Rect& absPixelBounds);

	virtual void relayout(const Rect& parentPixelBounds);
	virtual int getHeightUnits() const;
	virtual void update(InputManager& inputManager);
	virtual std::optional<UIElementID> onClick(InputManager&, UIElementID thisID);
	virtual bool checkHover(InputManager&) const;
	virtual void render();

protected:
	static void beginPixelRect(const Rect& r);
	static void drawBox(const glm::vec3& col);
	void drawLabelLeft(const std::string& text, float scaleX);
};

class UIListLayout {
public:
	float rowHeightPx = 40.0f;
	float spacingPx = 4.0f;
	float paddingPx = 4.0f;
	float headerExtentPx = 200.0f;

	Rect contentRectVertical(const Rect& outer, float headerHeightPx) const;
	Rect contentRectHorizontal(const Rect& outer, float headerWidthPx) const;

	int estimateExtraRows(int elementCount) const;
	int estimateExtraColumns(int elementCount) const;

	void layoutVertical(const Rect& contentBounds, std::vector<UIElementID>& elements) const;
	void layoutHorizontal(const Rect& contentBounds, std::vector<UIElementID>& elements) const;
};

class UIPanel : public UIElement {
public:
	UIPanel(std::string label, const Rect& bounds);
};

class UIContainer : public UIElement {
public:
	UIElementID headerID;
	std::vector<UIElementID> elements;
	UIListLayout layout;
	bool showHeader = true;
	UIFlowDirection flowDirection = UIFlowDirection::Vertical;

	UIContainer(std::string label, const Rect& bounds, UIElementID headerID);

	int getHeightUnits() const override;
	float getPreferredHeightPx(const UIListLayout& layoutRef) const override;
	void addElement(UIElementID id);
	void setColor(const glm::vec3& col) override;
	void update(InputManager& inputManager) override;
	std::optional<UIElementID> onClick(InputManager&, UIElementID thisID) override;

	void relayout(const Rect& parentPixelBounds);
	virtual float getHeaderHeightPx() const;
	float getHeaderWidthPx() const;

	void setVerticalLayout();
	void setHorizontalLayout();

	virtual Rect getHeaderBounds() const;
	virtual Rect getContentBounds() const;
	virtual void layoutChildren();

	void render() override;
};

class UIExpansionPanel : public UIElement {
public:
	UIElementID headerID;
	UIElementID contentID;
	bool isExpanded = false;
	bool isHovered = false;
	bool expandRight = false;
	glm::vec3 hoverColor{0.3f, 0.3f, 0.3f};
	UIListLayout layout;

	UIExpansionPanel(std::string label, const Rect& bounds, UIElementID header, UIElementID content);

	void addElement(UIElementID id);
	float getPreferredHeightPx(const UIListLayout& layoutRef) const override;
	int getHeightUnits() const override;
	void setColor(const glm::vec3& col) override;

	Rect getHeaderBounds() const;
	Rect getContentBounds() const;
	bool checkHover(InputManager&) const override;
	void update(InputManager&) override;
	std::optional<UIElementID> onClick(InputManager&, UIElementID thisID) override;
	void render() override;
};

class UIButton : public UIElement {
public:
	std::function<void()> onClickCallback;

	UIButton(std::string label, const Rect& bounds, std::function<void()> cb);
	std::optional<UIElementID> onClick(InputManager&, UIElementID thisID) override;
};

class UIValueButton : public UIElement {
public:
	std::function<void(int)> onClickValueCallback;
	unsigned int value;
	bool isHovered = false;
	glm::vec3 hoverColor = {0.2f, 0.2f, 0.2f};
	glm::vec3 nonHoveredColor = {0.5f, 0.5f, 0.5f};

	UIValueButton(std::string label, const Rect& bounds);

	void update(InputManager& inputManager) override {
		color = checkHover(inputManager) ? hoverColor : nonHoveredColor;
	}

	void setColor(const glm::vec3& col) override {
		hoverColor = col - glm::vec3{0.2f, 0.2f, 0.2f};
		nonHoveredColor = col;
	}

	std::optional<UIElementID> onClick(InputManager&, UIElementID thisID) override;
};

class UIReadOnlyField : public UIElement {
public:
	std::function<std::string()> valueProvider;

	UIReadOnlyField(std::string label, const Rect& bounds, std::function<std::string()> vp);
	void render() override;
};

class UIReadWriteField : public UIElement {
public:
	std::function<std::string()> valueProvider;
	std::function<void(std::string)> valueSetter;
	std::string text = "";
	size_t caretIndex = 0;
	size_t selectionStart = 0;
	size_t selectionEnd = 0;
	bool selected = false;
	glm::vec3 hoverColor = {0.2f, 0.2f, 0.2f};
	glm::vec3 nonHoverColor = {0.5f, 0.5f, 0.5f};
	glm::vec3 selectedColor = {1.0f, 1.0f, 1.0f};

	UIReadWriteField(std::string label, const Rect& bounds);

	void setColor(const glm::vec3& color) override {
		nonHoverColor = color;
		hoverColor = nonHoverColor + glm::vec3{0.1f, 0.1f, 0.1f};
		selectedColor = nonHoverColor + glm::vec3{0.2f, 0.2f, 0.2f};
	}

	void update(InputManager&) override;
	void render() override;
	std::optional<UIElementID> onClick(InputManager& inputManager, UIElementID thisID) override;

	void insertChar(char c);
	void backspace();
	void escape();
	void enter();
	void moveCaretLeft();
	void moveCaretRight();

	void drawLabelLeft(const std::string& text, float scaleX, int caretIndex);
};

class UIButtonToggle : public UIElement {
public:
	bool toggled = false;
	glm::vec3 onColor{0.5f, 0.5f, 0.5f};
	glm::vec3 offColor{0.7f, 0.7f, 0.7f};
	std::function<void(bool)> onToggleCallback;

	UIButtonToggle(std::string label, const Rect& bounds, std::function<void(bool)> cb);

	void setColor(const glm::vec3& col) override;
	void update(InputManager& inputManager) override;
	std::optional<UIElementID> onClick(InputManager&, UIElementID thisID) override;
};

class UIPrefab : public UIElement {
public:
	PrefabID prefabID;
	bool selected = false;
	glm::vec3 onColor{0.5f, 0.5f, 0.5f};
	glm::vec3 offColor{0.7f, 0.7f, 0.7f};
	std::function<void(PrefabID)> onClickCallback;

	UIPrefab(
		std::string label,
		const Rect& bounds,
		std::function<void(PrefabID)> cb,
		PrefabID prefabID
	);

	void update(InputManager& inputManager) override;
	void setColor(const glm::vec3& col) override;
	std::optional<UIElementID> onClick(InputManager&, UIElementID thisID) override;
};;

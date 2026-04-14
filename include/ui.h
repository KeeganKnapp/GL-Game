#pragma once

#include <functional>
#include <string>
#include <tuple>
#include <vector>

#include <glm/glm.hpp>
#include "ui-bridge.h"

#include "registry.h"
#include "Engine/Component.h"
#include "Engine/GameObject.h"
#include "Editor/GameObjectPrefab.h"

class GameObject;
class UIListLayout;
class UIElement;

struct Rect {
	glm::vec2 pos;
	glm::vec2 scale;
};

class UIFactory {
public:
	Registry<UIElement, UIElementID> uiElements;

	static UIFactory& instance();

	UIFactory(const UIFactory&) = delete;
	UIFactory& operator=(const UIFactory&) = delete;

	static UIElement* getUIElement(UIElementID id);
	static UIElementID createUIElement(UIElementType type);
	static UIElementID createUIFromDefinition(const UIDefinition& def);
	static UIElementID createUIForGameObject(
		unsigned int id,
		Registry<GameObject, ObjectID>& gobjReg,
		Registry<Component, ComponentID>& compReg
	);
	static UIElementID createUIForPrefab(
		unsigned int id,
		Registry<GameObjectPrefab, PrefabID>& prefabReg,
		std::function<void(PrefabID)> onSelectCallback
	);
	static glm::vec3 getColorForElementType(UIElementType type);

private:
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
	virtual int getHeightUnits() const;
	virtual void update(glm::vec2 mouse);
	virtual void onClick(std::tuple<glm::vec2, int, int> mouseClick);
	virtual bool checkHover(glm::vec2 mouse) const;
	virtual void render();

protected:
	static void beginPixelRect(const Rect& r);
	static void drawBox(const glm::vec3& col);
	static void drawLabelLeft(const std::string& text, float scaleX);
};

class UIListLayout {
public:
	float rowHeightPx = 40.0f;
	float spacingPx = 6.0f;
	float paddingPx = 8.0f;

	Rect contentRect(const Rect& outer, float headerHeightPx = 0.0f) const;
	int estimateExtraRows(int elementCount) const;
	void layoutVertical(const Rect& contentBounds, std::vector<UIElementID>& elements) const;
};

class UIPanel : public UIElement {
public:
	UIPanel(std::string label, const Rect& bounds);
};

class UIContainer : public UIElement {
public:
	UIElement* header;
	std::vector<UIElementID> elements;
	UIListLayout layout;
	bool showHeader = true;

	UIContainer(std::string label, const Rect& bounds);

	int getHeightUnits() const override;
	float getPreferredHeightPx(const UIListLayout& layoutRef) const override;
	void addElement(UIElementID id);
	void setColor(const glm::vec3& col) override;
	void update(glm::vec2 mouse) override;
	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override;

	virtual float getHeaderHeightPx() const;
	virtual Rect getHeaderBounds() const;
	virtual Rect getContentBounds() const;
	virtual void layoutChildren();

	void render() override;
};

class UIExpansionPanel : public UIElement {
public:
	UIElement* header;
	UIContainer* content;
	bool isExpanded = false;
	bool isHovered = false;
	glm::vec3 hoverColor{0.3f, 0.3f, 0.3f};
	UIListLayout layout;

	UIExpansionPanel(std::string label, const Rect& bounds);

	void addElement(UIElementID id);
	float getPreferredHeightPx(const UIListLayout& layoutRef) const override;
	int getHeightUnits() const override;
	void setColor(const glm::vec3& col) override;

	Rect getHeaderBounds() const;
	Rect getContentBounds() const;
	bool checkHover(glm::vec2 mouse) const override;
	void update(glm::vec2 mouse) override;
	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override;
	void render() override;
};

class UIButton : public UIElement {
public:
	std::function<void()> onClickCallback;

	UIButton(std::string label, const Rect& bounds, std::function<void()> cb);
	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override;
};

class UIReadOnlyField : public UIElement {
public:
	std::function<std::string()> valueProvider;

	UIReadOnlyField(std::string label, const Rect& bounds, std::function<std::string()> vp);
	void render() override;
};

class UIButtonToggle : public UIElement {
public:
	bool toggled = false;
	glm::vec3 onColor{0.5f, 0.5f, 0.5f};
	glm::vec3 offColor{0.7f, 0.7f, 0.7f};
	std::function<void(bool)> onToggleCallback;

	UIButtonToggle(std::string label, const Rect& bounds, std::function<void(bool)> cb);

	void setColor(const glm::vec3& col) override;
	void update(glm::vec2 mouse) override;
	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override;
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

	void update(glm::vec2 mouse) override;
	void setColor(const glm::vec3& col) override;
	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override;
};

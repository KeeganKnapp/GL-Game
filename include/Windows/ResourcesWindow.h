#include "EditorWindow.h"
#include "Editor/GameObjectPrefab.h"
#include "registry.h"
#include <tuple>
#include "ui.h"

#pragma once

class ResourcesWindow : public EditorWindow {
public:
	Registry<GameObjectPrefab,PrefabID>& prefabRegistry;
	PrefabID selectedPrefabID = -1;

	ResourcesWindow(const Rect& bounds, string name, Registry<GameObjectPrefab, PrefabID>& prefabRegistry) : 
	EditorWindow(bounds, name), prefabRegistry(prefabRegistry)
	{}


	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override {
		container.onClick(mouseClick);
	}

	void setSelectedPrefab(PrefabID id) {
		selectedPrefabID = id;

		for (UIElementID elID : container.elements) {
			UIPrefab* el = dynamic_cast<UIPrefab*>(UIFactory::getUIElement(elID));
			if (!el) continue;

			el->selected = (el->prefabID == id);
		}

	}

	void clearSelectedPrefab() {
		selectedPrefabID = -1;

		for (UIElementID elID : container.elements) {
			UIPrefab* el = dynamic_cast<UIPrefab*>(UIFactory::getUIElement(elID));
			if (!el) continue;

			el->selected = false;
		}
	}

	PrefabID addPrefab(GameObjectPrefab* obj) {
		std::unique_ptr<GameObjectPrefab> uptr(obj);	
		PrefabID prefabID = prefabRegistry.add(std::move(uptr));

		UIElementID elID = UIFactory::createUIForPrefab(prefabID, prefabRegistry, [this](PrefabID id) {
			setSelectedPrefab(id);
		});

		container.addElement(elID);

		return prefabID;
	}

	GameObjectPrefab* getPrefab(PrefabID id) {
		return prefabRegistry.tryGet(id);
	}

};

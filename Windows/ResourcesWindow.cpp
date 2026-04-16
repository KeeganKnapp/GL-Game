#include "Windows/ResourcesWindow.h"
#include <string>


	ResourcesWindow::ResourcesWindow(const Rect& bounds, std::string name, Registry<GameObjectPrefab, PrefabID>& prefabRegistry) : 
	EditorWindow(bounds, name), prefabRegistry(prefabRegistry)
	{}


	void ResourcesWindow::onClick(InputManager& inputManager)  {
		if(!checkHover(inputManager)) return;

		auto elID = container->onClick(inputManager, containerID);
		if(elID)	
			notifyClickUI(*elID);	
	}

	void ResourcesWindow:: setSelectedPrefab(PrefabID id) {
		selectedPrefabID = id;

		for (UIElementID elID : container->elements) {
			UIPrefab* el = dynamic_cast<UIPrefab*>(UIFactory::getUIElement(elID));
			if (!el) continue;

			el->selected = (el->prefabID == id);
		}

	}

	void ResourcesWindow:: clearSelectedPrefab() {
		selectedPrefabID = -1;

		for (UIElementID elID : container->elements) {
			UIPrefab* el = dynamic_cast<UIPrefab*>(UIFactory::getUIElement(elID));
			if (!el) continue;

			el->selected = false;
		}
	}

	PrefabID ResourcesWindow::addPrefab(GameObjectPrefab* obj) {
		std::unique_ptr<GameObjectPrefab> uptr(obj);	
		PrefabID prefabID = prefabRegistry.add(std::move(uptr));

		UIElementID elID = UIFactory::createUIForPrefab(prefabID, prefabRegistry, [this](PrefabID id) {
			setSelectedPrefab(id);
		});

		container->addElement(elID);

		return prefabID;
	}

	GameObjectPrefab* ResourcesWindow::getPrefab(PrefabID id) {
		return prefabRegistry.tryGet(id);
	}


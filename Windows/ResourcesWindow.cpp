#include "Windows/ResourcesWindow.h"
#include <string>


	ResourcesWindow::ResourcesWindow(const Rect& bounds, std::string name, Registry<GameObjectPrefab, PrefabID>& prefabRegistry) : 
	EditorWindow(bounds, name), prefabRegistry(prefabRegistry)
	{}


	void ResourcesWindow::onClick(InputManager& inputManager)  {
		UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));
		if(!container) return;

		if(!checkHover(inputManager)) return;

		auto elID = container->onClick(inputManager, containerID);
		if(elID)	
			notifyClickUI(*elID);	
	}

	void ResourcesWindow:: setSelectedPrefab(PrefabID id) {
		UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));
		if(!container) return;
		selectedPrefabID = id;

		for (UIElementID elID : container->elements) {
			UIPrefab* el = dynamic_cast<UIPrefab*>(UIFactory::getUIElement(elID));
			if (!el) continue;

			el->selected = (el->prefabID == id);
		}

	}

	void saveScene(Scene& scene) {

	}

	void loadScene(std::string sceneName) {



	}


	void ResourcesWindow:: clearSelectedPrefab() {
		UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));
		if(!container) return;
		selectedPrefabID = -1;

		for (UIElementID elID : container->elements) {
			UIPrefab* el = dynamic_cast<UIPrefab*>(UIFactory::getUIElement(elID));
			if (!el) continue;

			el->selected = false;
		}
	}

	PrefabID ResourcesWindow::addPrefab(GameObjectPrefab* obj) {
		UIContainer* container = dynamic_cast<UIContainer*>(UIFactory::instance().getUIElement(containerID));
		if(!container) return 0;

		std::unique_ptr<GameObjectPrefab> uptr(obj);	
		PrefabID prefabID = prefabRegistry.add(
			std::move(uptr)
		);

		UIElementID elID = UIFactory::createUIForPrefab(prefabID, prefabRegistry, [this](PrefabID id) {
			setSelectedPrefab(id);
		});

		container->addElement(elID);

		return prefabID;
	}

	GameObjectPrefab* ResourcesWindow::getPrefab(PrefabID id) {
		return prefabRegistry.tryGet(id);
	}


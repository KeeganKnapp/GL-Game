#pragma once
#include "EditorWindow.h"
#include "Editor/GameObjectPrefab.h"
#include "registry.h"
#include <tuple>
#include <string>
#include "ui.h"


class ResourcesWindow : public EditorWindow {
public:
	Registry<GameObjectPrefab,PrefabID>& prefabRegistry;
	PrefabID selectedPrefabID = -1;

	ResourcesWindow(const Rect& bounds, std::string name, Registry<GameObjectPrefab, PrefabID>& prefabRegistry);

	void onClick(std::tuple<glm::vec2, int, int> mouseClick) override;

	void setSelectedPrefab(PrefabID id);

	void clearSelectedPrefab();

	PrefabID addPrefab(GameObjectPrefab* obj);

	GameObjectPrefab* getPrefab(PrefabID id);
};

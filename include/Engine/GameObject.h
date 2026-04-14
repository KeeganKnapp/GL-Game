#pragma once
#include <typeindex>
#include <unordered_map>
#include <vector>
#include <memory>
#include <type_traits>
#include <string>

#include "registry.h"
#include "Engine/Scene.h"

class Character;
class TransformComponent;

class GameObject {
public:
	std::vector<ComponentID> components;
	std::unordered_map<std::type_index, ComponentID> componentTypeMap;
	//Registry<Component, ComponentID>& componentRegistry;
	Scene& scene;

	std::string name; 
	std::vector<ObjectID> childrenIDs;
	TransformComponent* transform = nullptr;
	float repeatX = 64.0f;
	float repeatY = 64.0f;
	bool isSolid = false;



	GameObject(Scene& scene);

	
	template<typename T>
	ObjectID addNewComponent() {
		ComponentID id = scene.registerComponent(std::make_unique<T>());
		auto ptr = dynamic_cast<T*>(scene.getComponent(id));

		ptr->setOwner(this);

		componentTypeMap[typeid(T)] = id;
		components.push_back(id);

		if constexpr (std::is_same_v<T, TransformComponent>) {
			transform = ptr;
		}

		return id;
	}

	template<typename T>
	T* getComponent() {
		auto it = componentTypeMap.find(typeid(T));
		if (it != componentTypeMap.end()) {
			return dynamic_cast<T*>(scene.getComponent(it->second));
		}
		return nullptr;
	}

	std::vector<ComponentID>& getAllComponents();

 
	void addChild(ObjectID childID);

};

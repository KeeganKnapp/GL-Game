#pragma once
#include <typeindex>
#include <unordered_map>
#include <vector>
#include <memory>
#include <type_traits>
#include <string>

#include "Components/TransformComponent.h"
#include "registry.h"
#include "Engine/Scene.h"

class Character;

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



	GameObject(Scene& scene) : scene(scene) {


	}

	
	template<typename T>
	T* getComponent() {
		auto it = componentTypeMap.find(typeid(T));
		if (it != componentTypeMap.end()) {
			return dynamic_cast<T*>(scene.getComponent(it->second));
		}
		return nullptr;
	}

	vector<ComponentID>& getAllComponents() {
		return components;
	}


	template<typename T>
	ComponentID addNewComponent() {
		auto ptr = std::make_unique<T>();

		ComponentID id = scene.registerComponent(ptr);

		ptr->setOwner(this);

		componentTypeMap[typeid(T)] = id;
		components.push_back(id);

    		if constexpr (std::is_same_v<T, TransformComponent>) {
        		transform = ptr;
    		}

		return id;
	}
 
	void addChild(ObjectID childID) {
		childrenIDs.push_back(childID);
	}

};

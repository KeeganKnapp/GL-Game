#pragma once
#include <GL/freeglut_std.h>
#include <typeindex>
#include <unordered_map>
#include <vector>
#include <string>

#include "registry.h"
#include "Engine/Scene.h"

class Character;
class TransformComponent;

class GameObject {
public:
	std::vector<ComponentID> components;
	std::unordered_map<std::type_index, ComponentID> componentTypeMap;

	std::string name; 
	std::vector<ObjectID> childrenIDs;
	
	TransformComponent& transform;

	float repeatX = 64.0f;
	float repeatY = 64.0f;
	bool isSolid = false;

	int health = 100;
	int lastDamageTime = 0;

	GameObject(TransformComponent& transform);

	void damage(int d) {
		if(glutGet(GLUT_ELAPSED_TIME) > lastDamageTime + 1000) {
			lastDamageTime = glutGet(GLUT_ELAPSED_TIME);
			health -= d;
		}
	}

	template<typename T>
	void addComponent(ComponentID id) {
		components.push_back(id);
		componentTypeMap[std::type_index(typeid(T))] = id;
	}

	template<typename T>
	ComponentID getComponent() {
		auto it = componentTypeMap.find(typeid(T));
		if (it != componentTypeMap.end()) {
			return it->second;
		}
		return 0;
	}

	std::vector<ComponentID>& getAllComponents();

 
	void addChild(ObjectID childID);

};

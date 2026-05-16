#pragma once
#include <string>
#include "ui-bridge.h"
#include "nlohmann/json.hpp"

class GameObject;


using json = nlohmann::json_abi_v3_12_0::json;

class Component {
public:
	GameObject* owner = nullptr;
	virtual ~Component() = default;

	Component(GameObject* owner) : owner(owner) {}

	virtual void start() {}

	virtual void update(float dt) {}

	virtual UIDefinition getUI() = 0;

	virtual json serialize() const {
		return {
			{"type", getTypeName()}
		};
	}

	virtual std::string getTypeName() const = 0;


	std::string getType() {
		return typeid(*this).name();
	}	

};

#pragma once
#include <string>
#include "ui-bridge.h"
#include "Engine/GameObject.h"



class Component {
	public:
		GameObject* owner = nullptr;
		virtual ~Component() = default;

		virtual void setOwner(GameObject* obj) {
			owner = obj;
		}

		virtual void start() {}

		virtual void update(float dt) {}

		virtual UIDefinition getUI() = 0;


		std::string getType() {
			return typeid(*this).name();
		}	

};

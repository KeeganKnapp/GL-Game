#include <string>
#include "ui-bridge.h"
#pragma once

class GameObject;

class Component {
	public:
		GameObject* owner = nullptr;
		virtual ~Component() = default;

		virtual void start() {}

		virtual void update(float dt) {}

		virtual UIDefinition getUI() = 0;


		std::string getType() {
			return typeid(*this).name();
		}	

};

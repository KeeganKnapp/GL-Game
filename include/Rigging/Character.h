#include "Bone.h"
#include <nlohmann/json.hpp>
#pragma once

using namespace std;
using json = nlohmann::json;

using namespace std;

//class for character, which holds and draws bone hierarchy
class Character {
public:
	Bone* root;
	float x, y;
	float direction = 1;
	
	void drawCharacter();
	void moveCharacter(float dx, float dy);
};




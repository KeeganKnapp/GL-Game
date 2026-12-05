#pragma once
#include "Engine/Scene.h"
#include "registry.h"
#include <string>
#include <vector>
#include <map>

class Bone;
class Character;



class Animation {
public:

	std::vector<ComponentID> characterRendererComponents;


	float currentTime;
	float duration = 0.0f;
	
	void update(float deltaTime) {
		currentTime += deltaTime;
		if (currentTime > duration) {
			currentTime = 0.0f;
		}
	};

	void addKeyframe(Bone* bone, float time, float rotation); 
	static void createAnimationFromJson(Animation* animation, std::string animName, Bone*);
	void applyKeyframe(); 


private:
	std::map<Bone*, std::vector<std::pair<float, float>>> keyframes;
	std::map<Bone*, std::vector<std::pair<float, std::pair<float, float>>>> translationKeyframes;
};



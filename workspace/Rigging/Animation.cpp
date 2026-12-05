#include "Components/CharacterRendererComponent.h"
#include "Engine/Scene.h"
#include "Rigging/Bone.h"
#include "Rigging/Animation.h"
#include "Rigging/Character.h"
#include "nlohmann/json.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>




void Animation::addKeyframe(Bone* bone, float time, float rotation)
{
	if (keyframes.find(bone) == keyframes.end()) {
		keyframes[bone] = std::vector<std::pair<float, float>>();
		keyframes[bone].push_back(std::make_pair(time, rotation));
	}
	else {
		auto& frames = keyframes[bone];
		auto it = std::lower_bound(
			frames.begin(), 
			frames.end(), 
			std::make_pair(time, rotation),
			[](const std::pair<float, float>& a, const std::pair<float, float>& b) {
				return a.first < b.first;
			});
		frames.insert(it, std::make_pair(time, rotation));
	}

	auto& frames = keyframes[bone];

	float totalDuration = 0.0f;
	for (const auto& pair : keyframes[bone]) {
		if (pair.first > totalDuration) {
			totalDuration = pair.first;
		}
	}

	if (totalDuration > duration) {
		duration = totalDuration;
	}

	std::vector<std::pair<float, float>> interpolatedFrames;
	for (float i = 0.0; i <= totalDuration; i += 0.1f) {
		//fill in time gaps with linearly interpolated frames
		auto it = std::lower_bound(frames.begin(), frames.end(), std::make_pair(i, 0),
			     [](const std::pair<float, float>& a, const std::pair<float, float>& b) {
			     return a.first < b.first;
			     });
		if (it == frames.end()) {
			interpolatedFrames.push_back(frames.back());
		}
		else if (it == frames.begin()) {
			interpolatedFrames.push_back(frames.front());
		}
		else {
			auto prev = it - 1;
			float t = (i - prev->first) / (it->first - prev->first);
			float interpolatedRotation = prev->second + t * (it->second - prev->second);
			interpolatedFrames.push_back(std::make_pair(i, interpolatedRotation));
		}
	}
	keyframes[bone] = interpolatedFrames;

}

void Animation::applyKeyframe()
{
	for (auto& pair : keyframes) {
		Bone* bone = pair.first;
		std::vector<std::pair<float, float>>& frames = pair.second;

		auto it = std::lower_bound(frames.begin(), frames.end(), std::make_pair(currentTime, 0),
			     [](const std::pair<float, float>& a, const std::pair<float, float>& b) {
			     return a.first < b.first;
			     });
		if (it == frames.end()) {
			bone->rotation = frames.back().second;
		}
		else if (it == frames.begin()) {
			bone->rotation = frames.front().second;
		}
		else {
			auto prev = it - 1;
			float t = (currentTime - prev->first) / (it->first - prev->first);
			bone->rotation = prev->second + t * (it->second - prev->second);
		}
	}
}

void Animation::createAnimationFromJson(Animation* animation, std::string animName, Bone* root) {
	using json = nlohmann::json_abi_v3_12_0::json;
	std::ifstream file("Animations/" + animName + ".json");
	if(!file.is_open()) {
		std::cerr << "Failed to open animation\n";
		return;
	}

	json j;
	file >> j;

	std::string name = j["name"];
	
	std::vector<Bone*> boneList;
	root->collectBones(boneList);

	std::cout << "collected bones: ";
	for(Bone* b : boneList) 
		std::cout << b->name << std::endl;

	for(auto& [boneName, keyframes] : j["tracks"].items()) {
		Bone* found = nullptr;
		for(Bone* bone : boneList) {
			if(bone->name == boneName) {
				found = bone;
				break;
    			} 
		}

		if(!found) {
			std::cout << "Bone " << boneName << " not found" << std::endl;
			continue;
		}

		for (auto& kf : keyframes) {
			float time = kf["time"];
			float rotation = kf["rotation"];
			std::cout << "Adding keyframe to" << boneName << "at time " << time << std::endl;
			animation->addKeyframe(found, time, rotation);
		}
		
	}

}



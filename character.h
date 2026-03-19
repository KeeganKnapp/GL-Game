#include <GL/glut.h>
#include <GL/freeglut.h>
#include <stdio.h>
#include <FreeImage.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <vector>
#include <algorithm>
#include <map>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

using namespace std;

class Bone {
public:
	string name;
	GLuint tex = -1;
	int layer = 0;
	float w, h;
	float pivotX, pivotY; //where the bones joint is relative to the parent
	float originX, originY; //where the bones joint is inside itself, relative to the texture
	glm::mat4 finalTransformation;
	float rotation;
	Bone * parent;
	std::vector<Bone*> children;

	void drawBone();
	void collectBones(vector<Bone*>& boneList);
	void translateBone(float dx, float dy);
	void transformRecursive(glm::mat4 parentTransformation);
	void rotateBone(float angle);
	
};

class Character {
public:
	Bone* root;
	int x, y;
	
	void drawCharacter();
	void moveCharacter(float dx, float dy);
};

class Animation {
public:
	float currentTime;
	float duration = 0.0f;
	
	void update(float deltaTime) {
		currentTime += deltaTime;
		if (currentTime > duration) {
			currentTime = 0.0f;
		}
	}

	void addKeyframe(Bone* bone, float time, float rotation) {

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

		vector<pair<float, float>> interpolatedFrames;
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
/*
	void addKeyframeTranslation(Bone * bone, float time, float x, float y)
	{
		if (translationKeyframes.find(bone) == translationKeyframes.end()) {
			translationKeyframes[bone] = std::vector<std::pair<float, float>>();
			translationKeyframes[bone].push_back(std::make_pair(time, rotation));
		}
		else {
			auto& frames = translationKeyframes[bone];
			auto it = std::lower_bound(
				frames.begin(), 
				frames.end(), 
				std::make_pair(time, rotation),
				[](const std::pair<float, float>& a, const std::pair<float, float>& b) {
					return a.first < b.first;
				});
			frames.insert(it, std::make_pair(time, rotation));
		}

		auto& frames = translationKeyframes[bone];
		
		float totalDuration = 0.0f;
		for (const auto& pair : translationKeyframes[bone]) {
			if (pair.first > totalDuration) {
				totalDuration = pair.first;
			}
		}

		if (totalDuration > duration) {
			duration = totalDuration;
		}

		vector<pair<float, float>> interpolatedFrames;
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
		translationKeyframes[bone] = interpolatedFrames;

	}
*/
	void applyKeyframe() {
		for (auto& pair : keyframes) {
			Bone* bone = pair.first;
			vector<std::pair<float, float>>& frames = pair.second;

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
private:
	std::map<Bone*, std::vector<std::pair<float, float>>> keyframes;
	std::map<Bone*, std::vector<std::pair<float, std::pair<float, float>>>> translationKeyframes;
};





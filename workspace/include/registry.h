#pragma once
#include <unordered_map>
#include <memory>

using ObjectID = unsigned int;
using WindowID = unsigned int;
using UIElementID = unsigned int;
using ComponentID = unsigned int;
using PrefabID = unsigned int;


template<typename T, typename IDType = unsigned int>
class Registry {
public:
	IDType add(std::unique_ptr<T> obj) {
		IDType id = nextID++;
		objects[id] = std::move(obj);
		return id;
	};


	T& get(IDType id) {
		return *objects.at(id);
	};


	T* tryGet(IDType id) {
		auto it = objects.find(id);
		if (it != objects.end()) {
			return it->second.get();
		}
		return nullptr;
	};

	const auto& getAll() {
		return objects;	
	};

	void remove(IDType id) {
		objects.erase(id);
	};


	void clear() {
		objects.clear();
		nextID = 1;
	}

private:
	IDType nextID = 1;
	std::unordered_map<IDType, std::unique_ptr<T>> objects;
};

#pragma once
#include <functional>
#include <optional>
#include <string>
#include <vector>


enum class UIElementType { Element, Container, Button, ToggleButton, ExpansionPanel, ReadOnlyField, ValueButton,
	ReadWriteField};

struct UIDefinition {
	UIElementType type = UIElementType::Element;
	std::string label = "";
	std::optional<unsigned int> value;
	std::optional<std::vector<UIDefinition>> children;
	std::optional<std::function<void()>> onClickCallback = nullptr;
	std::optional<std::function<void(bool)>> onToggleCallback = nullptr;
	std::optional<std::function<std::string()>> readOnlyValueCallback = nullptr;
	std::optional<std::function<void(std::string)>> writeValueCallback = nullptr;
	std::optional<bool> expandRight = false;
};


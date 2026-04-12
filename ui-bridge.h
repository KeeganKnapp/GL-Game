#pragma once
#include <functional>
#include <string>
#include <vector>

class GameObject;

enum class UIElementType { Element, Container, Button, ToggleButton, ExpansionPanel, ReadOnlyField, Draggable};

struct UIDefinition {
    UIElementType type = UIElementType::Element;
    std::string label = "";
    std::vector<UIDefinition> children;
    std::function<void()> onClickCallback = nullptr;
    std::function<void(bool)> onToggleCallback = nullptr;
    std::function<std::string()> readOnlyValueCallback = nullptr;
};

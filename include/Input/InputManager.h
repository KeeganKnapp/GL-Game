#pragma once
#include <string>
#include <unordered_map>
#include "Input/InputAction.h"

class UIReadWriteField;

class InputManager {
public:
	void setKeyDown(unsigned char key, bool down);
	void setSpecialKeyDown(int key, bool down);
	void setMouseButton(int button, bool down);
	void setMousePosition(int x, int y);
	void setInputAction(InputAction action, bool down);
	void endFrame();

	void update(float dt);

	bool isInputActionDown(InputAction) const;
	bool wasInputActionDown(InputAction) const;

	bool isKeyDown(unsigned char key) const;
	bool wasKeyDown(unsigned char key) const;

	bool isSpecialKeyDown(int key) const;
	bool wasSpecialKeyDown(int key) const;

	bool isMouseButtonDown(int button) const;
	bool wasMouseButtonDown(int button) const;

	bool wasMouseButtonReleased(int button) const;
	bool wasKeyReleased(int key) const;

	void setTextEdit(UIReadWriteField* el);
	UIReadWriteField* getTextEdit();


	int mouseX = 0;
	int mouseY = 0;

private:
	
	UIReadWriteField* fieldToEdit;

	std::unordered_map<int, bool> currentKeys;
	std::unordered_map<int, bool> previousKeys;

	std::unordered_map<int, bool> currentSpecialKeys;
	std::unordered_map<int, bool> previousSpecialKeys;

	std::unordered_map<int, bool> currentMouseButtons;
	std::unordered_map<int, bool> previousMouseButtons;

	std::unordered_map<InputAction, bool> currentInputActions;
	std::unordered_map<InputAction, bool> previousInputActions;

};








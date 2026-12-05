#include "Input/InputManager.h"
#include "ui.h"
#include <GLFW/glfw3.h>


void InputManager::setKeyDown(unsigned char key, bool down) {
	if(fieldToEdit && down) {
		if(key == 8) { //backspace
			fieldToEdit->backspace();
		}
		else if(key == 13) { //enter
			fieldToEdit->enter();
			fieldToEdit = nullptr;
		}
		else if(key == 27) { //esc
			fieldToEdit->escape();
			fieldToEdit = nullptr;
		}
		else
		fieldToEdit->insertChar(key);
	}
	else
	currentKeys[key] = down;

}
void InputManager::setSpecialKeyDown(int key, bool down) {
	if(fieldToEdit && down)	{
		if(key == GLFW_KEY_LEFT)
			fieldToEdit->moveCaretLeft();
		else if(key == GLFW_KEY_RIGHT)
			fieldToEdit->moveCaretRight();
	}
	else
	currentSpecialKeys[key] = down;
}
void InputManager::setMouseButton(int button, bool down) {
	currentMouseButtons[button] = down;
}
void InputManager::setMousePosition(int x, int y) {
	mouseX = x;
	mouseY = y;
}



void InputManager::setInputAction(InputAction action, bool down) {
	currentInputActions[action] = down;
}

bool InputManager::isKeyDown(unsigned char key) const {
	auto it = currentKeys.find((int)key);
	return it != currentKeys.end() && it->second;
}
bool InputManager::isSpecialKeyDown(int key) const {
	auto it = currentSpecialKeys.find((int)key);
	return it != currentSpecialKeys.end() && it->second;
}
bool InputManager::wasKeyDown(unsigned char key) const {
	bool now = false;
	bool prev = false;

	auto itNow = currentKeys.find((int)key);
	if (itNow != currentKeys.end()) now = itNow->second;

	auto itPrev = previousKeys.find((int)key);
	if (itPrev != previousKeys.end()) prev = itPrev->second;

	return now && !prev;
}
bool InputManager::wasSpecialKeyDown(int key) const {
	bool now = false;
	bool prev = false;

	auto itNow = currentSpecialKeys.find((int)key);
	if (itNow != currentSpecialKeys.end()) now = itNow->second;

	auto itPrev = previousSpecialKeys.find((int)key);
	if (itPrev != previousSpecialKeys.end()) prev = itPrev->second;

	return now && !prev;
}
bool InputManager::isMouseButtonDown(int button) const {
	auto it = currentMouseButtons.find((int)button);
	return it != currentMouseButtons.end() && it->second;
}

bool InputManager::isInputActionDown(InputAction inputAction) const {
	auto it = currentInputActions.find(inputAction);
	return it != currentInputActions.end() && it->second;
}

bool InputManager::wasInputActionDown(InputAction inputAction) const {
	bool now = false;
	bool prev = false;

	auto itNow = currentInputActions.find(inputAction);
	if (itNow != currentInputActions.end()) now = itNow->second;

	auto itPrev = previousInputActions.find(inputAction);
	if (itPrev != previousInputActions.end()) prev = itPrev->second;

	return now && !prev;
}






void InputManager::update(float dt) {
	if(isKeyDown('a'))
		setInputAction(InputAction::WalkLeft, true);
	if(isKeyDown('d'))
		setInputAction(InputAction::WalkRight, true);
	if(isKeyDown(' '))
		setInputAction(InputAction::Jump, true);


	if(!isKeyDown('a'))
		setInputAction(InputAction::WalkLeft, false);
	if(!isKeyDown('d'))
		setInputAction(InputAction::WalkRight, false);
	if(!isKeyDown(' '))
		setInputAction(InputAction::Jump, false);
}


void InputManager::setTextEdit(UIReadWriteField* el) {
	fieldToEdit = el;
}


UIReadWriteField* InputManager::getTextEdit() {
	return fieldToEdit;
}


bool InputManager::wasMouseButtonDown(int button) const {
	bool now = false;
	bool prev = false;

	auto itNow = currentMouseButtons.find((int)button);
	if (itNow != currentMouseButtons.end()) now = itNow->second;

	auto itPrev = previousMouseButtons.find((int)button);
	if (itPrev != previousMouseButtons.end()) prev = itPrev->second;

	return now && !prev;
}

bool InputManager::wasMouseButtonReleased(int button) const {
	bool now = false;
	bool prev = false;

	auto itNow = currentMouseButtons.find(button);
	if (itNow != currentMouseButtons.end()) now = itNow->second;

	auto itPrev = previousMouseButtons.find(button);
	if (itPrev != previousMouseButtons.end()) prev = itPrev->second;

	return !now && prev;
}

bool InputManager::wasKeyReleased(int key) const {
	bool now = false;
	bool prev = false;

	auto itNow = currentKeys.find(key);
	if (itNow != currentKeys.end()) now = itNow->second;

	auto itPrev = previousKeys.find(key);
	if (itPrev != previousKeys.end()) prev = itPrev->second;

	return !now && prev;

}


void InputManager::endFrame() {
	previousKeys = currentKeys;
	previousSpecialKeys = currentSpecialKeys;
	previousMouseButtons = currentMouseButtons;
	previousInputActions = currentInputActions;
}



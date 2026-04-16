#pragma once
#include <string>
#include <unordered_map>

class UIReadWriteField;

class InputManager {
public:
	void setKeyDown(unsigned char key, bool down);
	void setSpecialKeyDown(int key, bool down);
	void setMouseButton(int button, bool down);
	void setMousePosition(int x, int y);
	void endFrame();

	bool isKeyDown(unsigned char key) const;
	bool wasKeyDown(unsigned char key) const;

	bool isSpecialKeyDown(int key) const;
	bool wasSpecialKeyDown(int key) const;

	bool isMouseButtonDown(int button) const;
	bool wasMouseButtonDown(int button) const;

	bool wasMouseButtonReleased(int button) const;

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

};








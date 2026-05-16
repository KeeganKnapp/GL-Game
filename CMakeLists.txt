cmake_minimum_required(VERSION 3.16)
project(MyProgram LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(APP_NAME "Game" CACHE STRING "Output executable name")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(App 

	Engine/GameObject.cpp
	Engine/PhysicsEngine.cpp
	Engine/Scene.cpp

	Rigging/Bone.cpp
	Rigging/Character.cpp
	Rigging/Animation.cpp
	Rigging/Character.cpp

	Components/CameraComponent.cpp
	Components/CharacterRendererComponent.cpp
	Components/PhysicsComponent.cpp
	Components/RendererComponent.cpp
	Components/TransformComponent.cpp
	Components/ControlsComponent.cpp
	Components/EnemyComponent.cpp

	Rendering/RenderEngine.cpp

	Windows/EditorWindow.cpp
	Windows/GameWindow.cpp
	Windows/ResourcesWindow.cpp
	Windows/Window.cpp

	Input/InputManager.cpp


	Editor/GameObjectFactory.cpp
	Editor/ComponentFactory.cpp

	ui.cpp

	main.cpp
)

set_target_properties(App PROPERTIES OUTPUT_NAME ${APP_NAME})


target_link_libraries(App PRIVATE SDL2 GL freeimage glut SDL2_mixer)
target_include_directories(App PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(App PRIVATE ${CMAKE_SOURCE_DIR})



file(COPY Sound DESTINATION ${CMAKE_BINARY_DIR})
file(COPY Sprites DESTINATION ${CMAKE_BINARY_DIR})
file(COPY Animations DESTINATION ${CMAKE_BINARY_DIR})





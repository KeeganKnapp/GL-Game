cmake_minimum_required(VERSION 3.16)
project(MyProgram LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(APP_NAME "Game" CACHE STRING "Output executable name")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 1. Standard CMake packages (OpenGL provides both GL and GLU)
foreach(pkg IN ITEMS OpenGL GLUT GLEW SDL2 glm glfw3)
    find_package(${pkg} REQUIRED)
endforeach()

# 2. Libraries without CMake configs on Fedora (via PkgConfig)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)

# 3. FreeImage (ships without CMake or pkg-config files on Fedora)
find_path(FREEIMAGE_INCLUDE_DIR FreeImage.h REQUIRED)
find_library(FREEIMAGE_LIBRARY NAMES freeimage REQUIRED)

add_executable(${APP_NAME} 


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

	src/gl.c

	main.cpp
)

set_target_properties(${APP_NAME} PROPERTIES OUTPUT_NAME ${APP_NAME})


target_link_libraries(
	${APP_NAME} 
	PRIVATE SDL2 
	GL 
	freeimage 
	glut 
	SDL2_mixer
	glfw
	GLEW
	GL
	GLU
)

target_include_directories(${APP_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(${APP_NAME} PRIVATE ${CMAKE_SOURCE_DIR})



file(COPY Sound DESTINATION ${CMAKE_BINARY_DIR})
file(COPY Sprites DESTINATION ${CMAKE_BINARY_DIR})
file(COPY Animations DESTINATION ${CMAKE_BINARY_DIR})





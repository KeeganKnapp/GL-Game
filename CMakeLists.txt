cmake_minimum_required(VERSION 3.16)
project(MyProgram LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(App 
	main.cpp
	Engine/GameObject.cpp
	Rigging/Bone.cpp
	Rigging/Character.cpp
	Rigging/Animation.cpp
	Rigging/Character.cpp
	Editor/GameObjectFactory.cpp
)

target_link_libraries(App PRIVATE SDL2 GL freeimage glut SDL2_mixer)
target_include_directories(App PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(App PRIVATE ${CMAKE_SOURCE_DIR})



file(COPY Sound DESTINATION ${CMAKE_BINARY_DIR})
file(COPY Sprites DESTINATION ${CMAKE_BINARY_DIR})
file(COPY Animations DESTINATION ${CMAKE_BINARY_DIR})



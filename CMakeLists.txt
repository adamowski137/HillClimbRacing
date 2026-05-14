cmake_minimum_required(VERSION 3.30)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(hill)

add_executable(${PROJECT_NAME} 
  main.cpp
  core/Window/Window.cpp
  core/WorldGeneration/SinusLevel.cpp 
  core/Vehicles/VehicleInstance.cpp
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")
set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Wall")


target_link_libraries(${PROJECT_NAME} PRIVATE SDL2)

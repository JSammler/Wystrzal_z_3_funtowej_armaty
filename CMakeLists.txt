cmake_minimum_required(VERSION 4.3.1)
project(Wystrzal_z_3_funtowej_armaty)

set(CMAKE_CXX_STANDARD 23)

include_directories(physics)

add_subdirectory(gui)

add_executable(Wystrzal_z_3_funtowej_armaty
        physics/PhysicsCalculations.cpp
        physics/PhysicsCalculations.hpp
        physics/ProjectileState.hpp
        physics/Simulation.cpp
        physics/Simulation.hpp
        physics/SimulationConfig.hpp
        physics/Validation.cpp
        physics/Validation.hpp
        physics/Vec2.hpp
        main.cpp
        physics/SaveResults.hpp
        physics/SaveResults.cpp
        physics/Target.hpp
        physics/Target.cpp)

target_link_libraries(Wystrzal_z_3_funtowej_armaty PRIVATE gui)

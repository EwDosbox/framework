################################################################################
# Common Framework for Computer Graphics Courses at FI MUNI.
#
# Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
# All rights reserved.
#
# Course: PV112 (Project Template)
################################################################################
# Generates the lecture.
visitlab_generate_lecture(PV112 project
    EXTRA_FILES
        enums/Action.cpp
        enums/Action.hpp

        helper/BRandom.cpp
        helper/BRandom.hpp
        helper/Utility.cpp
        helper/Utility.hpp

        logic/InputHandler.cpp
        logic/InputHandler.hpp
        logic/PlayerCamera.cpp
        logic/PlayerCamera.hpp
        logic/SceneObject.cpp
        logic/SceneObject.hpp

        world/World.cpp
        world/World.hpp
        world/MenuWorld.cpp
        world/MenuWorld.hpp
        world/ForestWorld.cpp
        world/ForestWorld.hpp
        world/CreditsWorld.cpp
        world/CreditsWorld.hpp
)

target_include_directories(PV112_project PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/enums
    ${CMAKE_CURRENT_SOURCE_DIR}/helper
    ${CMAKE_CURRENT_SOURCE_DIR}/logic
    ${CMAKE_CURRENT_SOURCE_DIR}/world
)

add_subdirectory(enums)
add_subdirectory(helper)
add_subdirectory(logic)
add_subdirectory(world)
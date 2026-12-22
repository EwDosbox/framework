################################################################################
# Common Framework for Computer Graphics Courses at FI MUNI.
#
# Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
# All rights reserved.
#
# Course: PV112 (Project Template)
################################################################################
target_sources(PV112_project PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/PlayerCamera.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/PlayerCamera.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SceneObject.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SceneObject.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/InputHandler.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/InputHandler.hpp
)
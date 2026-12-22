################################################################################
# Common Framework for Computer Graphics Courses at FI MUNI.
#
# Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
# All rights reserved.
#
# Course: PV112 (Project Template)
################################################################################
target_sources(PV112_project PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/World.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/World.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MenuWorld.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/MenuWorld.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ForestWorld.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ForestWorld.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CreditsWorld.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CreditsWorld.hpp
)
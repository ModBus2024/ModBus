cmake_minimum_required(VERSION 3.5)

project(ModBus VERSION 0.1)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

include_directories(
    ${CMAKE_SOURCE_DIR}/Framework/include
    ${CMAKE_SOURCE_DIR}/Framework
    ${CMAKE_SOURCE_DIR}/Service/include
    ${CMAKE_SOURCE_DIR}/Service/
    ${CMAKE_SOURCE_DIR}/Vendors/include
    ${CMAKE_SOURCE_DIR}/CoMod/include
    ${CMAKE_SOURCE_DIR}/CoMod/
    ${CMAKE_SOURCE_DIR}/UI_QML/Helper/include
)

message(STATUS "Included QML files and Resource")
file(GLOB_RECURSE UI_SOURCES 
    #${CMAKE_SOURCE_DIR}/UI_QML/*.qml
    ${CMAKE_SOURCE_DIR}/UI_QML/Helper/include/*.h
    ${CMAKE_SOURCE_DIR}/UI_QML/Helper/src/*.cpp
)


file(GLOB_RECURSE FRAMEWORK_SOURCES 
    ${CMAKE_SOURCE_DIR}/Framework/include/*.h
    ${CMAKE_SOURCE_DIR}/Framework/src/*.cpp
)

file(GLOB_RECURSE SERVICE_SOURCES 
    ${CMAKE_SOURCE_DIR}/Service/*.h
    ${CMAKE_SOURCE_DIR}/Service/src/*.cpp
)

file(GLOB_RECURSE COMOD_SOURCES 
    ${CMAKE_SOURCE_DIR}/CoMod/*.h
    ${CMAKE_SOURCE_DIR}/CoMod/src/*.cpp
)

# Find required packets for project
message(STATUS "Required to find QtQuick packets")
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Quick QuickControls2)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Quick QuickControls2 Core5Compat)

# Running all Sub-CMakeLists
add_subdirectory(Framework)
add_subdirectory(Service)
add_subdirectory(UI_QML)
add_subdirectory(CoMod)


set(PROJECT_SOURCES
        main.cpp
        ${FRAMEWORK_SOURCES}
        ${UI_SOURCES}
        ${SERVICE_SOURCES}
        ${COMOD_SOURCES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(${PROJECT_NAME}
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        ${CMAKE_SOURCE_DIR}/UI_QML/Resource.qrc
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET ${PROJECT_NAME} APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(${PROJECT_NAME} SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(${PROJECT_NAME}
            ${PROJECT_SOURCES}
        )
    endif()
endif()

message(STATUS "Linking QML libraries")
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Quick
    Qt${QT_VERSION_MAJOR}::QuickControls2
    Framework Service UI CoMod
)
# Link library Qt5Compat as public in order to use it from QML side
target_link_libraries(${PROJECT_NAME} PUBLIC Qt${QT_VERSION_MAJOR}::Core5Compat)

target_precompile_headers(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR}/Framework/include/Core/pch.h)

# Optionally, set the SUBSYSTEM property explicitly (this option will show log on the termial console)
#set_target_properties(${PROJECT_NAME} PROPERTIES LINK_FLAGS "/SUBSYSTEM:CONSOLE")

set_target_properties(${PROJECT_NAME} PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(${PROJECT_NAME})
endif()

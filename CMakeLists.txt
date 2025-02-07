cmake_minimum_required(VERSION 3.5)

project(ModBus VERSION 0.1)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Turn QML_FLAG ON in case want to build project with QtQuick (Turn OFF if QWidget)
set(QML_FLAG 1)

if (${QML_FLAG} EQUAL 1)
    #If project implemented using QtQuick (UI: QML - Service: C++)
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
else()
    #If project implemented using QtWidget (UI: C++ - Service: C++)
    include_directories(
        ${CMAKE_SOURCE_DIR}/Framework/include
        ${CMAKE_SOURCE_DIR}/Framework
        ${CMAKE_SOURCE_DIR}/UI/include
        ${CMAKE_SOURCE_DIR}/UI
        ${CMAKE_SOURCE_DIR}/Service/include
        ${CMAKE_SOURCE_DIR}/Service/
        ${CMAKE_SOURCE_DIR}/Vendors/include
        ${CMAKE_SOURCE_DIR}/CoMod/include
        ${CMAKE_SOURCE_DIR}/CoMod/
    )
endif()

if (${QML_FLAG} EQUAL 1)
    message(STATUS "Included QML files and Resource")
    file(GLOB_RECURSE UI_SOURCES 
        ${CMAKE_SOURCE_DIR}/UI_QML/*.qml
        ${CMAKE_SOURCE_DIR}/UI_QML/Resource/*
        ${CMAKE_SOURCE_DIR}/UI_QML/*.qrc
        ${CMAKE_SOURCE_DIR}/UI_QML/*.h
        ${CMAKE_SOURCE_DIR}/UI_QML/*.cpp
    )
else()
    file(GLOB_RECURSE UI_SOURCES 
        ${CMAKE_SOURCE_DIR}/UI/include/*.h
        ${CMAKE_SOURCE_DIR}/UI/src/*.cpp
        ${CMAKE_SOURCE_DIR}/UI/src/*.ui
    )
endif()


file(GLOB_RECURSE FRAMEWORK_SOURCES 
    ${CMAKE_SOURCE_DIR}/Framework/include/*.h
    ${CMAKE_SOURCE_DIR}/Framework/src/*.cpp
)

if (${QML_FLAG} EQUAL 1)
    # Remove Factory/creator for QWidget in case using QtQuick
    list(REMOVE_ITEM FRAMEWORK_SOURCES
    "${CMAKE_SOURCE_DIR}/Framework/include/Factory/ModBusWin64Creator.h"
    "${CMAKE_SOURCE_DIR}/Framework/src/Factory/ModBusWin64Creator.cpp"
    )
else()
    # Remove Factory/creator for QtQuick in case using QWidget
    list(REMOVE_ITEM FRAMEWORK_SOURCES
    "${CMAKE_SOURCE_DIR}/Framework/include/Factory/ModBusWin64CreatorQtQuick.h"
    "${CMAKE_SOURCE_DIR}/Framework/src/Factory/ModBusWin64CreatorQtQuick.cpp"
    )
endif()

file(GLOB_RECURSE SERVICE_SOURCES 
    ${CMAKE_SOURCE_DIR}/Service/*.h
    ${CMAKE_SOURCE_DIR}/Service/src/*.cpp
)

file(GLOB_RECURSE COMOD_SOURCES 
    ${CMAKE_SOURCE_DIR}/CoMod/*.h
    ${CMAKE_SOURCE_DIR}/CoMod/src/*.cpp
)

# Find required packets for project
if (${QML_FLAG} EQUAL 1)
    message(STATUS "Required to find QtQuick packets")
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Quick QuickControls2)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Quick QuickControls2)
else()
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
endif()

# Define flag _QML in case QML_FLAG is ON
if (${QML_FLAG} EQUAL 1)
    message(STATUS "Defined flag _QML")
    add_compile_definitions(_QML)
endif()


# Running all Sub-CMakeLists
add_subdirectory(Framework)
add_subdirectory(Service)
if (${QML_FLAG} EQUAL 1)
    message(STATUS "Running Sub-CMakeList UI_QML")
    add_subdirectory(UI_QML)
else()
    add_subdirectory(UI)
endif()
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

if (${QML_FLAG} EQUAL 1)
    message(STATUS "Linking QML libraries")
    target_link_libraries(${PROJECT_NAME} PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Quick
        Qt${QT_VERSION_MAJOR}::QuickControls2
        Framework Service UI CoMod
    )
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Framework Service UI CoMod)
endif()

target_precompile_headers(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR}/Framework/include/Core/pch.h)

# Optionally, set the SUBSYSTEM property explicitly (this option will show log on the termial console)
set_target_properties(${PROJECT_NAME} PROPERTIES LINK_FLAGS "/SUBSYSTEM:CONSOLE")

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

project(Framework VERSION 0.1)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

file(GLOB_RECURSE FRAMEWORK_SOURCES ${CMAKE_SOURCE_DIR}/Framework/src/*.cpp)
if (${QML_FLAG} EQUAL 1)
    # Remove Factory/creator for QWidget in case using QtQuick
    list(REMOVE_ITEM FRAMEWORK_SOURCES
    "${CMAKE_SOURCE_DIR}/Framework/src/Factory/ModBusWin64Creator.cpp"
    )
else()
    # Remove Factory/creator for QtQuick in case using QWidget
    list(REMOVE_ITEM FRAMEWORK_SOURCES
    "${CMAKE_SOURCE_DIR}/Framework/src/Factory/ModBusWin64CreatorQtQuick.cpp"
    )
endif()


set(DEFINITION_FLAG
    -D_DYNAMIC_BUILD=0
    -D_DYNAMIC_IMPORT=0
    -D_ON_FRAMEWORK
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

add_library(${PROJECT_NAME} STATIC ${FRAMEWORK_SOURCES})
if (${QML_FLAG} EQUAL 1)
    message(STATUS "Linking QML libraries")
    target_link_libraries(${PROJECT_NAME} PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Quick
        Qt${QT_VERSION_MAJOR}::QuickControls2
    )
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
endif()

target_compile_definitions(${PROJECT_NAME} PUBLIC ${DEFINITION_FLAG})
target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR}/Vendors/bin)
target_link_libraries(${PROJECT_NAME} PUBLIC spdlogd)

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

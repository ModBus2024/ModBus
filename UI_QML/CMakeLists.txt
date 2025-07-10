project(UI VERSION 0.1)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Quick QuickControls2)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Quick QuickControls2)

# Gather all Qml and Resource files
file(GLOB_RECURSE UI_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/Helper/src/*.cpp)
file(GLOB_RECURSE QML_FILES ${CMAKE_CURRENT_SOURCE_DIR}/*.qml)
file(GLOB_RECURSE RESOURCE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/Resource/*)

add_library(${PROJECT_NAME} STATIC ${UI_SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE Framework)
target_link_libraries(${PROJECT_NAME} PRIVATE 
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Quick
    Qt${QT_VERSION_MAJOR}::QuickControls2
)

# Define the .qrc file path
set(QRC_FILE ${CMAKE_CURRENT_SOURCE_DIR}/Resource.qrc)

# Open Resource.qrc file
#set(QRC_CONTENT "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n")
set(QRC_CONTENT "${QRC_CONTENT}<RCC>\n")
set(QRC_CONTENT "${QRC_CONTENT}    <qresource prefix=\"/\">\n")  # Prefix for qrc is "/"

# Refresh all new qml or resource file
foreach(file ${QML_FILES} ${RESOURCE_FILES})
    # Only get related path instead of full path
    # Ex: D:/ModBus_Project/ModBus/UI_QML/ModBusMain.qml -> ModBusMain.qml
    file(RELATIVE_PATH RELATIVE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/" "${file}")
    string(APPEND QRC_CONTENT "        <file>${RELATIVE_FILE}</file>\n")
endforeach()

# Close the QRC_CONENT and RCC tags
set(QRC_CONTENT "${QRC_CONTENT}    </qresource>\n")
set(QRC_CONTENT "${QRC_CONTENT}</RCC>\n")

# Write the updated content to the .qrc file
file(WRITE ${QRC_FILE} "${QRC_CONTENT}")

# Override the qrc file to the project
qt_add_resources(${PROJECT_NAME} ${QRC_FILE})

cmake_minimum_required(VERSION 3.16)

project(EightSigmentDisplay VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_AUTORCC ON)
find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Quick Sql)
find_package(Qt6 REQUIRED COMPONENTS Core)
qt_standard_project_setup(REQUIRES 6.8)
qt_add_executable(appEightSigmentDisplay
    main.cpp
)

qt_add_qml_module(appEightSigmentDisplay
    URI EightSigmentDisplay
    VERSION 1.0
    QML_FILES
        Main.qml
        QML_FILES
        QML_FILES
        SOURCES
        QML_FILES
        SOURCES wire.h
        SOURCES wiremodel.h wiremodel.cpp
        SOURCES nodemodel.h nodemodel.cpp
        SOURCES node.h
        SOURCES graphmodel.h graphmodel.cpp
        QML_FILES Wire.qml
        QML_FILES
        SOURCES remotenode.h
        QML_FILES RegisterCell.qml
        QML_FILES ByteCell.qml
        QML_FILES ControlUnit.qml
        QML_FILES Cpu.qml
        SOURCES rammodel.h rammodel.cpp
        QML_FILES RamLine.qml
        QML_FILES Ram.qml
        SOURCES dataformatter.h dataformatter.cpp
        QML_FILES ALU.qml
        RESOURCES Resources.qrc
        SOURCES
        SOURCES
        SOURCES cpu.h cpu.cpp
        SOURCES ISA.h
        SOURCES ISA.cpp
        SOURCES AppTypes.h
        QML_FILES ExtendedMemoryView.qml
        QML_FILES MemoryWindowController.qml
        SOURCES programdatabase.h programdatabase.cpp
)
qt_add_resources(appEightSigmentDisplay "icons"
    PREFIX "/"
    FILES play_button.png
)
# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appEightSigmentDisplay PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appEightSigmentDisplay
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appEightSigmentDisplay
    PRIVATE Qt6::Quick Qt6::Sql
)
target_link_libraries(appEightSigmentDisplay PRIVATE Qt6::Core)
target_link_libraries(appEightSigmentDisplay PRIVATE Qt6::Core)
target_link_libraries(appEightSigmentDisplay PRIVATE Qt6::Core)
target_link_libraries(appEightSigmentDisplay PRIVATE Qt6::Core)
target_link_libraries(appEightSigmentDisplay PRIVATE Qt6::Core)
target_link_libraries(appEightSigmentDisplay PRIVATE Qt6::Core)
target_link_libraries(appEightSigmentDisplay PRIVATE Qt6::Core)

include(GNUInstallDirs)
install(TARGETS appEightSigmentDisplay
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

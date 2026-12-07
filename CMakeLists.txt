cmake_minimum_required(VERSION 3.19)
project(MidicontrollerSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(MidicontrollerSimulator
    WIN32 MACOSX_BUNDLE

    # Main
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    # ID Management
    idmanager.h
    idmanager.cpp
    elementtype.h

    # Configuration
    config.h
    config.cpp
    configuration.h

    # Shared definitions
    color.h
    buttonfunction.h
    buttonmode.h

    # Bank Widget
    bankwidget.h
    bankwidget.cpp
    bankwidget.ui

    # Encoder Widget
    encoderwidget.h
    encoderwidget.cpp
    encoderwidget.ui

    # Button Widget
    buttonwidget.h
    buttonwidget.cpp
    buttonwidget.ui
    configuration.h
    configurationeditor.h configurationeditor.cpp
    debugconfigurationviewer.h debugconfigurationviewer.cpp debugconfigurationviewer.ui
)

qt_add_translations(
    TARGETS MidicontrollerSimulator
    TS_FILES MidicontrollerSimulator_en_BE.ts
)

target_link_libraries(MidicontrollerSimulator
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS MidicontrollerSimulator
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET MidicontrollerSimulator
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})
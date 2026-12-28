cmake_minimum_required(VERSION 3.19)
project(MidicontrollerSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools Test)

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

    # Configuration Editor
    configurationeditor.h
    configurationeditor.cpp

    # Debug Configuration Viewer
    debugconfigurationviewer.h
    debugconfigurationviewer.cpp
    debugconfigurationviewer.ui

    # Simulator Definitions
    Sim_ButtonState.h
    Sim_ElementType.h

    # Simulator LED
    sim_led.h
    sim_led.cpp
    sim_ledmanager.h
    sim_ledmanager.cpp
    sim_ledring.h
    sim_ledring.cpp

    # Simulator Encoder
    sim_encoder.h
    sim_encoder.cpp
    sim_encoderwidget.h
    sim_encoderwidget.cpp

    # Simulator Button
    sim_button.h
    sim_button.cpp
    sim_buttonwidget.h
    sim_buttonwidget.cpp

    # Simulator LCD
    sim_lcd.h
    sim_lcd.cpp
    sim_lcdwidget.h
    sim_lcdwidget.cpp

    # Simulator Bank
    sim_bank.h
    sim_bank.cpp
    sim_bankwidget.h
    sim_bankwidget.cpp

    # Simulator Controller
    sim_controller.h
    sim_controller.cpp
    sim_controllerwidget.h
    sim_controllerwidget.cpp
    sim_controllerwidget.ui

    # Presets
    preset.h
    preset.cpp
    presetmanager.h
    presetmanager.cpp

    # Preset Commands
    Command.h
    savepresetcommand.h
    savepresetcommand.cpp
    deletepresetcommand.h
    deletepresetcommand.cpp
    renamepresetcommand.h
    renamepresetcommand.cpp
    uploadpresetcommand.h
    uploadpresetcommand.cpp

    # Preset Receiver
    sim_presetreceiver.h
    sim_presetreceiver.cpp

    # Preset Manager Widget
    presetmanagerwidget.h
    presetmanagerwidget.cpp
    presetmanagerwidget.ui
    midimessage.h
    midimessage.cpp
    messagequeue.h
    midisender.h
    midisender.cpp
    midilimits.h
    miditext.h
    miditext.cpp
    midioutput.h
    monitoroutput.h
    monitoroutput.cpp
    logoutput.h
    logoutput.cpp
    presetexception.h
    midimonitorwidget.h
    midimonitorwidget.cpp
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

# Unit tests, start them in Qt Creator with Tools > Tests > Run All Tests
enable_testing()

function(add_unit_test name)
    qt_add_executable(${name} tests/${name}.cpp ${ARGN})
    target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(${name} PRIVATE Qt::Core Qt::Test)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

add_unit_test(tst_midimessage midimessage.cpp)
add_unit_test(tst_messagequeue)
add_unit_test(tst_simulation sim_bank.cpp sim_encoder.cpp sim_button.cpp midimessage.cpp)
add_unit_test(tst_preset preset.cpp config.cpp idmanager.cpp)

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

cmake_minimum_required(VERSION 3.19)
project(MidicontrollerSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.7 REQUIRED COMPONENTS Core Widgets LinguistTools Test)

qt_standard_project_setup()

qt_add_executable(MidicontrollerSimulator
    WIN32 MACOSX_BUNDLE

    # Hoofdprogramma
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    # ID-beheer
    idmanager.h
    idmanager.cpp
    elementtype.h

    # Configuratie
    config.h
    config.cpp
    configuration.h

    # Gedeelde definities
    color.h
    buttonfunction.h
    buttonmode.h

    # Bankwidget
    bankwidget.h
    bankwidget.cpp
    bankwidget.ui

    # Encoderwidget
    encoderwidget.h
    encoderwidget.cpp
    encoderwidget.ui

    # Knopwidget
    buttonwidget.h
    buttonwidget.cpp
    buttonwidget.ui

    # Configuratie-editor
    configurationeditor.h
    configurationeditor.cpp

    # Debugweergave van de configuratie
    debugconfigurationviewer.h
    debugconfigurationviewer.cpp
    debugconfigurationviewer.ui

    # Definities van de simulator
    Sim_ButtonState.h

    # Simulator: leds
    sim_led.h
    sim_led.cpp
    sim_ledmanager.h
    sim_ledmanager.cpp
    sim_ledring.h
    sim_ledring.cpp

    # Simulator: encoder
    sim_encoder.h
    sim_encoder.cpp
    sim_encoderwidget.h
    sim_encoderwidget.cpp

    # Simulator: knop
    sim_button.h
    sim_button.cpp
    sim_buttonwidget.h
    sim_buttonwidget.cpp

    # Simulator: LCD
    sim_lcd.h
    sim_lcd.cpp
    sim_lcdwidget.h
    sim_lcdwidget.cpp

    # Simulator: bank
    sim_bank.h
    sim_bank.cpp
    sim_bankwidget.h
    sim_bankwidget.cpp

    # Simulator: controller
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

    # Presetcommando's
    Command.h
    savepresetcommand.h
    savepresetcommand.cpp
    deletepresetcommand.h
    deletepresetcommand.cpp
    renamepresetcommand.h
    renamepresetcommand.cpp
    uploadpresetcommand.h
    uploadpresetcommand.cpp

    # Ontvanger van presets
    sim_presetreceiver.h
    sim_presetreceiver.cpp

    # Widget van het presetbeheer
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

# Unit tests, start ze in Qt Creator met Tools > Tests > Run All Tests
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

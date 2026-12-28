#include "midimonitorwidget.h"

namespace
{
QString typeToString(MidiMessageType type)
{
    switch (type)
    {
    case MidiMessageType::ControlChange:
        return "CC";

    case MidiMessageType::NoteOn:
        return "Note On";

    case MidiMessageType::NoteOff:
        return "Note Off";
    }

    return "Unknown";
}
}

// Constructor
MidiMonitorWidget::MidiMonitorWidget(QWidget* parent)
    : QPlainTextEdit(parent)
{
    setReadOnly(true);
    setMaximumBlockCount(MAX_LINES);

    setStyleSheet(
        "background-color: black;"
        "color: #00ff66;"
        "font-family: Consolas;"
        "font-size: 8pt;"
        );
}

// Add one message at the bottom of the monitor
void MidiMonitorWidget::addMessage(const QString& sourceName, const MidiMessage& message)
{
    QString line = sourceName;

    line += QString(" | %1 | kanaal %2 | nr %3 | waarde %4")
                .arg(typeToString(message.getType()))
                .arg(message.getChannel())
                .arg(message.getNumber())
                .arg(message.getValue());

    appendPlainText(line);
}

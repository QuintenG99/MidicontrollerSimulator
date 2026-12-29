#include "midimonitorwidget.h"
#include "miditext.h"

namespace Gui
{
using namespace Midi;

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

// Voegt onderaan in de monitor een bericht toe
void MidiMonitorWidget::addMessage(const QString& sourceName, const MidiMessage& message)
{
    appendPlainText(midiToText(sourceName, message));
}
} // namespace Gui

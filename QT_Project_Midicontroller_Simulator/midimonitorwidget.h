#ifndef MIDIMONITORWIDGET_H
#define MIDIMONITORWIDGET_H

#include <QPlainTextEdit>
#include <QString>

#include "midimessage.h"

class MidiMonitorWidget : public QPlainTextEdit
{
    Q_OBJECT

private:
    static constexpr int MAX_LINES = 500;

public:
    explicit MidiMonitorWidget(QWidget* parent = nullptr);

public slots:
    void addMessage(const QString& sourceName, const MidiMessage& message);
};

#endif // MIDIMONITORWIDGET_H

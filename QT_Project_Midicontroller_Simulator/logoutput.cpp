#include "logoutput.h"
#include "miditext.h"

#include <QFile>
#include <QTextStream>
#include <QTime>

namespace Midi
{
void LogOutput::send(const QString& sourceName, const MidiMessage& message)
{
    const QString line =
        QTime::currentTime().toString("HH:mm:ss.zzz") + " | " +
        midiToText(sourceName, message);

    std::lock_guard<std::mutex> lock(mutex);

    lines.append(line);

    // Forget the oldest message when the log is full
    if (lines.size() > MAX_LINES)
    {
        lines.removeFirst();
    }
}

bool LogOutput::saveToFile(const QString& filePath) const
{
    QStringList copy;

    // Copy first, so sending never has to wait for the disk
    {
        std::lock_guard<std::mutex> lock(mutex);
        copy = lines;
    }

    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        return false;
    }

    QTextStream stream(&file);

    for (const QString& line : copy)
    {
        stream << line << "\n";
    }

    stream.flush();

    return stream.status() == QTextStream::Ok;
}
} // namespace Midi

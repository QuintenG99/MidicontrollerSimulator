#include <QtTest>

#include <QFile>
#include <QTemporaryDir>

#include "preset.h"
#include "presetexception.h"

namespace Tests
{
using namespace Configuration;
using namespace Presets;

class PresetTest : public QObject
{
    Q_OBJECT

private:
    IDManager idManager;

    // Elke test begint met een lege map
    std::unique_ptr<QTemporaryDir> folder;
    QString filePath;

    void savePreset()
    {
        Config config(idManager);

        config.setBankCount(1);
        config.setBankName(1, "synths");
        config.setEncoderActive(1, 1, true);
        config.setEncoderMidiNote(1, 1, 20);
        config.setButtonMidiChannel(65, 10);

        QVERIFY(Preset(config, idManager).saveToFile(filePath, 1, "test"));
    }

    // De reden waarom het bestand geweigerd wordt, leeg als het aanvaard is
    QString loadError() const
    {
        try
        {
            Preset::loadFromFile(filePath, idManager);
        }
        catch (const PresetException& exception)
        {
            return exception.what();
        }

        return QString();
    }

    void replaceInFile(const QByteArray& oldText, const QByteArray& newText)
    {
        QFile file(filePath);

        QVERIFY(file.open(QIODevice::ReadOnly));
        QByteArray data = file.readAll();
        file.close();

        QVERIFY(data.contains(oldText));
        data.replace(oldText, newText);

        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(data);
    }

private slots:
    void init()
    {
        folder = std::make_unique<QTemporaryDir>();
        filePath = folder->filePath("0001.json");
    }

    void loadsWhatWasSaved()
    {
        savePreset();

        uint16_t id = 0;
        std::string name;

        const Preset preset =
            Preset::loadFromFile(filePath, idManager, &id, &name);

        const Config& config = preset.getConfiguration();

        QCOMPARE(id, 1);
        QCOMPARE(name, std::string("test"));
        QCOMPARE(config.getBankCount(), 1);
        QCOMPARE(config.getBank(1)->name, std::string("synths"));
        QVERIFY(config.getBank(1)->activeEncoders[0]);
        QVERIFY(config.getEncoder(1, 1)->midiNote == 20);
        QCOMPARE(config.getButton(65)->midiChannel, 10);
    }

    void refusesAWrongChannel()
    {
        savePreset();
        replaceInFile("\"midiChannel\": 10", "\"midiChannel\": 20");

        QCOMPARE(
            loadError(),
            QString("Button 1: MIDI channel 20 is not between 1 and 16.")
            );
    }

    void refusesADamagedFile()
    {
        savePreset();
        replaceInFile("{", "");

        QVERIFY(loadError().startsWith("The file is damaged"));
    }

    void refusesAMissingFile()
    {
        QCOMPARE(loadError(), QString("The file could not be opened."));
    }
};
} // namespace Tests

QTEST_GUILESS_MAIN(Tests::PresetTest)
#include "tst_preset.moc"

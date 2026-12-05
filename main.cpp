#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "MidicontrollerSimulator_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
    w.show();
    return QApplication::exec();
}

/*

A. Kritieke technische problemen
#	Bestand / klasse	Probleem	Gevolg
1	IDManager	De constructor IDManager() is gedeclareerd, maar ontbreekt in de getoonde .cpp.	Linkerfout zodra je een IDManager instantieert.
2	IDManager	encoderLedRingMap[8] wordt nergens geïnitialiseerd of gebruikt.	De array bevat onbepaalde waarden en heeft momenteel geen functie.
3	ObjectConfig / Config	ObjectConfig importeert "color.h", terwijl Config.h "Color.h" importeert.	Kan compilatiefouten geven op hoofdlettergevoelige bestandssystemen.
4	Config / ObjectConfig	std::optional wordt gebruikt.	Je project moet minstens C++17 gebruiken.*/
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QTabWidget;
class BankWidget;
class ButtonWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QTabWidget *encoderBankTabs = nullptr;

    ButtonWidget *buttonWidget = nullptr;

    void setupBankEncoders(
        BankWidget *bank,
        QTabWidget *encoderTabs,
        int bankNumber
        );
};

#endif // MAINWINDOW_H
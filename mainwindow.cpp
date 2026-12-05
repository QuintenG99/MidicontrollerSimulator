
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "bankwidget.h"
#include "encoderwidget.h"
#include "buttonwidget.h"

#include <QSplitter>
#include <QComboBox>
#include <QTabWidget>
#include <QVector>
#include <QStringList>
#include <QColor>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    // ========================================================
    // SPLITTER
    // ========================================================

    QSplitter *splitter = new QSplitter(Qt::Horizontal, ui->centralwidget);

    splitter->addWidget(ui->configwindow);
    splitter->addWidget(ui->frameSimulation);
    splitter->addWidget(ui->rightPanel);

    splitter->setChildrenCollapsible(false);

    // Initial width ratio: 1:5:1
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 5);
    splitter->setStretchFactor(2, 1);

    splitter->setSizes({170, 850, 170});

    ui->mainLayout->addWidget(splitter);


    // ========================================================
    // BANK CONFIGURATION
    // ========================================================

    while (ui->tabWidgetBanks->count() > 0) {

        QWidget *page = ui->tabWidgetBanks->widget(0);

        ui->tabWidgetBanks->removeTab(0);

        delete page;
    }

    ui->tabWidgetBanks->hide();


    // ========================================================
    // BANK COUNT SELECTION
    // ========================================================

    ui->comboBankCount->clear();

    ui->comboBankCount->addItem("Select number of banks", 0);

    for (int i = 1; i <= 8; i++) {

        ui->comboBankCount->addItem(
            QString::number(i),
            i
            );
    }

    ui->comboBankCount->setCurrentIndex(0);


    // ========================================================
    // ENCODER CONFIGURATION
    // ========================================================

    ui->labelEncoder->hide();

    encoderBankTabs = new QTabWidget();

    ui->encoderLayout->addWidget(encoderBankTabs);

    encoderBankTabs->hide();


    // ========================================================
    // BUTTON CONFIGURATION
    // ========================================================

    ui->labelButton->hide();

    buttonWidget = new ButtonWidget();

    ui->buttonLayout->addWidget(buttonWidget);


    // ========================================================
    // UPDATE AVAILABLE BANK NAMES
    // ========================================================

    auto updateAvailableBankNames = [this]()
    {
        QStringList bankNames;

        for (int i = 0; i < ui->tabWidgetBanks->count(); i++) {

            bankNames.append(
                ui->tabWidgetBanks->tabText(i)
                );
        }

        buttonWidget->setAvailableBanks(bankNames);
    };


    // ========================================================
    // CREATE BANKS WHEN SELECTION CHANGES
    // ========================================================

    connect(ui->comboBankCount,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this, updateAvailableBankNames](int index)
            {
                int bankCount = ui->comboBankCount->itemData(index).toInt();


                // ====================================================
                // REMOVE EXISTING BANK TABS
                // ====================================================

                while (ui->tabWidgetBanks->count() > 0) {

                    QWidget *page = ui->tabWidgetBanks->widget(0);

                    ui->tabWidgetBanks->removeTab(0);

                    delete page;
                }


                // ====================================================
                // REMOVE EXISTING ENCODER BANK TABS
                // ====================================================

                while (encoderBankTabs->count() > 0) {

                    QWidget *page = encoderBankTabs->widget(0);

                    encoderBankTabs->removeTab(0);

                    delete page;
                }


                // ====================================================
                // NO BANK SELECTION
                // ====================================================

                if (bankCount == 0) {

                    ui->tabWidgetBanks->hide();

                    encoderBankTabs->hide();

                    updateAvailableBankNames();

                    return;
                }


                // ====================================================
                // CREATE BANKS
                // ====================================================

                for (int i = 1; i <= bankCount; i++) {

                    BankWidget *bank = new BankWidget();

                    QString defaultName = "Bank " + QString::number(i);

                    bank->setBankName("");


                    // BANK CONFIGURATION TAB

                    ui->tabWidgetBanks->addTab(
                        bank,
                        defaultName
                        );


                    // ENCODER CONFIGURATION TAB

                    QTabWidget *encoderTabs = new QTabWidget();

                    encoderBankTabs->addTab(
                        encoderTabs,
                        defaultName
                        );


                    // CREATE ENCODERS FOR THIS BANK

                    setupBankEncoders(bank, encoderTabs, i);


                    // ====================================================
                    // UPDATE BANK TAB NAMES
                    // ====================================================

                    connect(bank,
                            &BankWidget::bankNameChanged,
                            this,
                            [this, bank, encoderTabs, defaultName, updateAvailableBankNames](const QString &name)
                            {
                                QString tabName = name.isEmpty()
                                ? defaultName
                                : name;


                                int bankIndex = ui->tabWidgetBanks->indexOf(bank);

                                if (bankIndex >= 0) {

                                    ui->tabWidgetBanks->setTabText(
                                        bankIndex,
                                        tabName
                                        );
                                }


                                int encoderBankIndex =
                                    encoderBankTabs->indexOf(encoderTabs);

                                if (encoderBankIndex >= 0) {

                                    encoderBankTabs->setTabText(
                                        encoderBankIndex,
                                        tabName
                                        );
                                }


                                // UPDATE BUTTON TARGET BANK NAMES

                                updateAvailableBankNames();
                            });
                }


                // ====================================================
                // UPDATE BUTTON TARGET BANK NAMES
                // ====================================================

                updateAvailableBankNames();


                // ====================================================
                // SHOW CONFIGURATION
                // ====================================================

                ui->tabWidgetBanks->show();

                encoderBankTabs->show();

                ui->tabWidgetBanks->setCurrentIndex(0);

                encoderBankTabs->setCurrentIndex(0);
            });
}


// ============================================================
// SETUP ENCODERS FOR ONE BANK
// ============================================================

void MainWindow::setupBankEncoders(
    BankWidget *bank,
    QTabWidget *encoderTabs,
    int bankNumber)
{
    QVector<EncoderWidget*> encoders;


    // ========================================================
    // CREATE 8 ENCODERS
    // ========================================================

    for (int i = 1; i <= 8; i++) {

        EncoderWidget *encoder = new EncoderWidget(encoderTabs);

        encoders.append(encoder);


        // UPDATE ENCODER TAB NAME

        QString defaultName = "Encoder " + QString::number(i);

        connect(encoder,
                &EncoderWidget::encoderNameChanged,
                this,
                [encoderTabs, encoder, defaultName](const QString &name)
                {
                    int tabIndex = encoderTabs->indexOf(encoder);

                    if (tabIndex >= 0) {

                        QString tabName = name.isEmpty()
                        ? defaultName
                        : name;

                        encoderTabs->setTabText(
                            tabIndex,
                            tabName
                            );
                    }
                });
    }


    // ========================================================
    // UPDATE VISIBLE ENCODERS
    // ========================================================

    auto updateEncoderTabs = [encoderTabs, encoders](const QList<int> &activeEncoders)
    {
        while (encoderTabs->count() > 0) {

            encoderTabs->removeTab(0);
        }


        for (int encoderNumber : activeEncoders) {

            if (encoderNumber < 1 || encoderNumber > encoders.size()) {
                continue;
            }

            EncoderWidget *encoder = encoders.at(encoderNumber - 1);

            QString tabName = encoder->encoderName().isEmpty()
                                  ? "Encoder " + QString::number(encoderNumber)
                                  : encoder->encoderName();

            encoderTabs->addTab(
                encoder,
                tabName
                );
        }
    };


    connect(bank,
            &BankWidget::activeEncodersChanged,
            this,
            updateEncoderTabs);


    updateEncoderTabs(bank->activeEncoders());


    // ========================================================
    // BANK LED COLOR: INITIAL STATE
    // ========================================================

    bool bankColorEnabled = bank->bankLedColorEnabled();

    QColor bankColor = bank->bankLedColor();

    for (EncoderWidget *encoder : encoders) {

        encoder->setBankLedColor(bankColor);

        encoder->setBankLedColorEnabled(bankColorEnabled);
    }


    // ========================================================
    // BANK LED COLOR: ENABLE / DISABLE
    // ========================================================

    connect(bank,
            &BankWidget::bankLedColorEnabledChanged,
            this,
            [encoders, bank](bool enabled)
            {
                QColor color = bank->bankLedColor();

                for (EncoderWidget *encoder : encoders) {

                    encoder->setBankLedColor(color);

                    encoder->setBankLedColorEnabled(enabled);
                }
            });


    // ========================================================
    // BANK LED COLOR: COLOR CHANGED
    // ========================================================

    connect(bank,
            &BankWidget::bankLedColorChanged,
            this,
            [encoders](const QColor &color)
            {
                for (EncoderWidget *encoder : encoders) {

                    encoder->setBankLedColor(color);
                }
            });
}


// ============================================================
// DESTRUCTOR
// ============================================================

MainWindow::~MainWindow()
{
    delete ui;
}

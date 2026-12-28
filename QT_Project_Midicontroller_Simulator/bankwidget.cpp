#include "bankwidget.h"
#include "ui_bankwidget.h"

#include <QColorDialog>
#include <QCheckBox>
#include <QPushButton>
#include <QLineEdit>
#include <QSignalBlocker>

namespace Gui
{
BankWidget::BankWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BankWidget)
    , currentColor(Qt::lightGray)
{
    ui->setupUi(this);


    // ========================================================
    // BANK NAME
    // ========================================================

    connect(ui->lineEditBankName,
            &QLineEdit::textChanged,
            this,
            &BankWidget::bankNameChanged);


    // ========================================================
    // ACTIVE ENCODERS
    // ========================================================

    QList<QCheckBox*> encoderCheckboxes = {
        ui->checkEncoder1,
        ui->checkEncoder2,
        ui->checkEncoder3,
        ui->checkEncoder4,
        ui->checkEncoder5,
        ui->checkEncoder6,
        ui->checkEncoder7,
        ui->checkEncoder8
    };

    for (QCheckBox *checkbox : encoderCheckboxes) {

        connect(checkbox,
                &QCheckBox::toggled,
                this,
                [this]()
                {
                    updateActiveEncoders();
                });
    }


    // ========================================================
    // BANK LED COLOR ENABLE / DISABLE
    // ========================================================

    ui->buttonChooseColor->setEnabled(
        ui->checkLedColor->isChecked()
        );

    connect(ui->checkLedColor,
            &QCheckBox::toggled,
            this,
            [this](bool enabled)
            {
                ui->buttonChooseColor->setEnabled(enabled);

                emit bankLedColorEnabledChanged(enabled);
            });


    // ========================================================
    // BANK LED COLOR SELECTION
    // ========================================================

    connect(ui->buttonChooseColor,
            &QPushButton::clicked,
            this,
            &BankWidget::chooseLedColor);
}


BankWidget::~BankWidget()
{
    delete ui;
}


// ============================================================
// BANK NAME
// ============================================================

void BankWidget::setBankName(const QString &name)
{
    ui->lineEditBankName->setText(name);
}


QString BankWidget::bankName() const
{
    return ui->lineEditBankName->text();
}


// ============================================================
// ACTIVE ENCODERS
// ============================================================

void BankWidget::setActiveEncoders(const QList<int> &encoders)
{
    QList<QCheckBox*> encoderCheckboxes = {
        ui->checkEncoder1,
        ui->checkEncoder2,
        ui->checkEncoder3,
        ui->checkEncoder4,
        ui->checkEncoder5,
        ui->checkEncoder6,
        ui->checkEncoder7,
        ui->checkEncoder8
    };

    for (int i = 0; i < encoderCheckboxes.size(); i++) {

        QSignalBlocker blocker(encoderCheckboxes[i]);

        encoderCheckboxes[i]->setChecked(
            encoders.contains(i + 1)
            );
    }
}


QList<int> BankWidget::activeEncoders() const
{
    QList<int> encoders;

    if (ui->checkEncoder1->isChecked()) encoders.append(1);
    if (ui->checkEncoder2->isChecked()) encoders.append(2);
    if (ui->checkEncoder3->isChecked()) encoders.append(3);
    if (ui->checkEncoder4->isChecked()) encoders.append(4);
    if (ui->checkEncoder5->isChecked()) encoders.append(5);
    if (ui->checkEncoder6->isChecked()) encoders.append(6);
    if (ui->checkEncoder7->isChecked()) encoders.append(7);
    if (ui->checkEncoder8->isChecked()) encoders.append(8);

    return encoders;
}


void BankWidget::updateActiveEncoders()
{
    emit activeEncodersChanged(activeEncoders());
}


// ============================================================
// BANK LED COLOR ENABLE / DISABLE
// ============================================================

void BankWidget::setBankLedColorEnabled(bool enabled)
{
    {
        QSignalBlocker blocker(ui->checkLedColor);

        ui->checkLedColor->setChecked(enabled);
    }

    ui->buttonChooseColor->setEnabled(enabled);
}


bool BankWidget::bankLedColorEnabled() const
{
    return ui->checkLedColor->isChecked();
}


// ============================================================
// BANK LED COLOR
// ============================================================

void BankWidget::setBankLedColor(const QColor &color)
{
    if (!color.isValid())
        return;

    currentColor = color;

    ui->colorPreview->setStyleSheet(
        QString("background-color: %1;")
            .arg(currentColor.name())
        );
}


QColor BankWidget::bankLedColor() const
{
    return currentColor;
}


// ============================================================
// CHOOSE BANK LED COLOR
// ============================================================

void BankWidget::chooseLedColor()
{
    QColor selectedColor = QColorDialog::getColor(
        currentColor,
        this,
        "Choose Bank LED Color"
        );

    if (selectedColor.isValid()) {

        currentColor = selectedColor;

        ui->colorPreview->setStyleSheet(
            QString("background-color: %1;")
                .arg(currentColor.name())
            );

        emit bankLedColorChanged(currentColor);
    }
}
} // namespace Gui

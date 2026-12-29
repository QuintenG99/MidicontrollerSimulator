#ifndef BANKWIDGET_H
#define BANKWIDGET_H

#include <QWidget>
#include <QString>
#include <QColor>
#include <QList>

namespace Ui {
class BankWidget;
}

namespace Gui
{
class BankWidget : public QWidget
{
    Q_OBJECT

public:

    explicit BankWidget(QWidget *parent = nullptr);
    ~BankWidget();

    // ========================================================
    // BANKNAAM
    // ========================================================

    void setBankName(const QString &name);
    QString bankName() const;

    // ========================================================
    // ACTIEVE ENCODERS
    // ========================================================

    void setActiveEncoders(const QList<int> &encoders);
    QList<int> activeEncoders() const;

    // ========================================================
    // LEDKLEUR VAN DE BANK
    // ========================================================

    void setBankLedColorEnabled(bool enabled);
    void setBankLedColor(const QColor &color);

    bool bankLedColorEnabled() const;
    QColor bankLedColor() const;

signals:

    // ========================================================
    // BANKNAAM
    // ========================================================

    void bankNameChanged(const QString &name);

    // ========================================================
    // ACTIEVE ENCODERS
    // ========================================================

    void activeEncodersChanged(const QList<int> &encoders);

    // ========================================================
    // LEDKLEUR VAN DE BANK
    // ========================================================

    void bankLedColorEnabledChanged(bool enabled);
    void bankLedColorChanged(const QColor &color);

private:

    Ui::BankWidget *ui;

    QColor currentColor;

    void updateActiveEncoders();
    void chooseLedColor();
};
} // namespace Gui

#endif // BANKWIDGET_H
#ifndef BANKWIDGET_H
#define BANKWIDGET_H

#include <QWidget>
#include <QString>
#include <QColor>
#include <QList>

namespace Ui {
class BankWidget;
}

class BankWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BankWidget(QWidget *parent = nullptr);
    ~BankWidget();

    // BANK NAME
    void setBankName(const QString &name);

    // ACTIVE ENCODERS
    QList<int> activeEncoders() const;

    // BANK LED COLOR
    bool bankLedColorEnabled() const;
    QColor bankLedColor() const;


signals:

    // BANK NAME
    void bankNameChanged(const QString &name);

    // ACTIVE ENCODERS
    void activeEncodersChanged(const QList<int> &encoders);

    // BANK LED COLOR
    void bankLedColorEnabledChanged(bool enabled);
    void bankLedColorChanged(const QColor &color);


private:

    Ui::BankWidget *ui;

    QColor currentColor;

    void updateActiveEncoders();
    void chooseLedColor();
};

#endif // BANKWIDGET_H
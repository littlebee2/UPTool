#ifndef CALWIDGET_H
#define CALWIDGET_H

#include <QWidget>
#include <QPlainTextEdit>
#include <QLineEdit>
#include <QLabel>
#include <QGroupBox>
class CalWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CalWidget(QWidget *parent = nullptr);

private:
    void setupUI();
    void setupSlots();

private slots:
    void input_TextChange();
    void Floatinput_TextChange(QString text);

private:
    QGroupBox *Float24GroupBox, *nkown0GroupBox, *nkown1GroupBox;
    QLabel *lb_1,*lb_2,*lb_3;
    QLineEdit *ledit_8,*ledit_16,*ledit_float24;
    QPlainTextEdit *output;

    bool Float24_to_hex(double value, uint8_t &out_high8, uint16_t &out_low16);
};

#endif // CALWIDGET_H

#ifndef ASMWIDGET_H
#define ASMWIDGET_H

#include <QWidget>
#include <QPlainTextEdit>
#include <QComboBox>
#include <QList>
#include <QCheckBox>
#include <QHash>
#include <QScrollBar>
class asmwidget : public QWidget
{
    Q_OBJECT
public:
    explicit asmwidget(QWidget *parent = nullptr);

private:
    QScrollBar *shareScrolBar;
    void setupUI(void);
    void setupSlots(void);
    void ptextEditChangeProcess();
    void updateOtherComboBoxes(QComboBox *source, uint8_t len);

    struct
    {
        QStringList m_items;//总对象总和
        uint8_t used_Index[6];//已经使用的下标
        int len;
    }ItemManage;

    QMap<QString, QString> registerMap = {
        {"DBGDAT", "0x002"}, {"DBGCON", "0x004"}, {"CXPC", "0x014"},
        {"CXSW", "0x016"}, {"P1INS", "0x019"}, {"P1OUT", "0x01A"},
        {"P1DIR", "0x01B"}, {"P2INS", "0x01C"}, {"P2OUT", "0x01D"},
        {"P2DIR", "0x01E"}, {"P1INTDIS", "0x01F"}, {"IIUCON2", "0x021"},
        {"IIUCON0", "0x022"}, {"IIUSTAT", "0x023"}, {"IIUCON1", "0x024"},
        {"IIUDAT", "0x025"}, {"IIUSTATE", "0x026"}, {"HTCON", "0x027"},
        {"AESDAT", "0x028"}, {"AESCON", "0x02A"}, {"CRCDAT", "0x02C"},
        {"CRC8DIN", "0x02E"}, {"WDCON", "0x037"}, {"CLKCON0", "0x038"},
        {"CLKCON1", "0x039"}, {"CLKCON2", "0x03A"}, {"CLKCON3", "0x03D"},
        {"CLKCON4", "0x03F"}, {"PREDAT", "0x040"}, {"RTCCON", "0x041"},
        {"PRECON2", "0x042"}, {"PRECON3", "0x043"}, {"PRECON4", "0x044"},
        {"PRECON5", "0x045"}, {"PRECON6", "0x046"}, {"PRECON7", "0x047"},
        {"PRECON8", "0x048"}, {"PRECON9", "0x049"}, {"PREPD", "0x04A"},
        {"USRBATRGL0", "0x04C"}, {"USRBATRGL1", "0x04D"}, {"USRBATRGL2", "0x04E"},
        {"USRBATRGL3", "0x04F"}, {"USRBATRGL4", "0x050"}, {"USRBATRGL5", "0x051"},
        {"USRBATRGL6", "0x052"}, {"USRBATRGL7", "0x053"}, {"PRESTAT", "0x05C"},
        {"WUP1W0", "0x05E"}, {"WUP1W1", "0x060"}, {"WUP2W0", "0x062"},
        {"WUP2W1", "0x064"}, {"WUP3W0", "0x066"}, {"PRET", "0x068"},
        {"PRE3T", "0x06A"}, {"RTCDAT", "0x06C"}, {"PRECON10", "0x06E"},
        {"PRECON11", "0x06F"}, {"ADCDAT", "0x072"}, {"ADCCON", "0x074"},
        {"BISTCON", "0x078"}, {"RSSICON", "0x07C"}, {"ULPADDR", "0x080"},
        {"ULPSEL", "0x082"}, {"ULPCON0", "0x084"}, {"ULPDAT", "0x085"},
        {"ULPCON1", "0x08A"}, {"T0CON0", "0x094"}, {"T0CON1", "0x095"},
        {"T0REG", "0x096"}, {"T0RLD", "0x098"}, {"T1CON0", "0x09A"},
        {"T1CON1", "0x09B"}, {"T1CON2", "0x09C"}, {"T1REG", "0x09E"},
        {"T1CAP", "0x0A0"}, {"T1CMP", "0x0A2"}, {"T2CON0", "0x0A4"},
        {"T2CON1", "0x0A5"}, {"T2REG", "0x0A6"}, {"T2RLD", "0x0A8"},
        {"RNGDAT", "0x0AA"}, {"RNGCON", "0x0AC"}, {"INTCON", "0x0AF"},
        {"INTFLAG0", "0x0B0"}, {"INTFLAG1", "0x0B1"}, {"INTFLAG2", "0x0B2"},
        {"INTEN0", "0x0B3"}, {"INTEN1", "0x0B4"}, {"INTEN2", "0x0B5"},
        {"SYSINTEN0", "0x0B6"}, {"SYSINTEN1", "0x0B7"}, {"INTSET0", "0x0B8"},
        {"INTSET1", "0x0B9"}, {"INTSET2", "0x0BA"}, {"INTCLR0", "0x0BB"},
        {"INTCLR1", "0x0BC"}, {"INTCLR2", "0x0BD"}, {"INTVEC", "0x0BE"},
        {"BATSYS0", "0x0C0"}, {"BATSYS1", "0x0C1"}, {"PRESWUP0", "0x0C2"},
        {"PRESW0P1", "0x0C4"}, {"PRESWUP2", "0x0C6"}, {"P1WRES", "0x0C8"},
        {"P2WRES", "0x0C9"}, {"USRBAT0", "0x0CA"}, {"USRBAT1", "0x0CB"},
        {"USRBAT2", "0x0CC"}, {"USRBAT3", "0x0CD"}, {"USRBAT4", "0x0CE"},
        {"USRBAT5", "0x0CF"}, {"USRBAT6", "0x0D0"}, {"USRBAT7", "0x0D1"},
        {"LFTUNEVBAT", "0x0D2"}, {"LFTUNEVDD", "0x0D4"}, {"LFSHCON", "0x0D6"},
        {"PCON0", "0x0D8"}, {"PCON1", "0x0D9"}, {"PCON2", "0x0DA"},
        {"SPI0CON0", "0x0E0"}, {"SPI0CON1", "0x0E1"}, {"SPI0DAT", "0x0E2"},
        {"SPI0STAT", "0x0E3"}, {"SPI1CON0", "0x0E4"}, {"SPI1CON1", "0x0E5"},
        {"SPI1DAT", "0x0E6"}, {"SPI1STAT", "0x0E7"}, {"P1ALTF", "0x0EC"},
        {"P2ALTF", "0x0EE"}, {"BITCNT", "0x0F0"}, {"BITSWAP", "0x0F2"},
        {"PREPOLL0", "0x0F7"}, {"PREPOLL1", "0x0F8"}, {"PRECON12", "0x0F9"},
        {"MSICON0", "0x0FA"}, {"MSICON1", "0x0FB"}, {"MSISTAT0", "0x0FC"},
        {"MSISTAT1", "0x0FD"}, {"INTFLAG3", "0x100"}, {"INTEN3", "0x101"},
        {"INTSET3", "0x102"}, {"INTCLR3", "0x103"}, {"TXPCON", "0x104"},
        {"CLKRSTCON", "0x105"}, {"VCOCALCON", "0x106"}, {"PLLCON", "0x107"},
        {"TXDAT", "0x108"}, {"TXSPC", "0x10A"}, {"ENCCON0", "0x10C"},
        {"ENCCON1", "0x10E"}, {"FREQCON0", "0x110"}, {"FREQCON1", "0x112"},
        {"BRGCON", "0x114"}, {"FSKCON", "0x116"}, {"FSKRMP", "0x117"},
        {"ASKCON", "0x118"}, {"ASKRMP", "0x11A"}, {"PACON", "0x11B"},
        {"PAPWR", "0x11C"}, {"PATRIM", "0x11D"}, {"PALIMIT", "0x11E"},
    };
    QComboBox *Ret;
    QComboBox *CanShu_1,*CanShu_2,*CanShu_3,*CanShu_4,*CanShu_5,*CanShu_6;
    QCheckBox *modeCheckBox;
    QPlainTextEdit *ptextEdit_input,*ptextEdit_output;

private slots:
    void ptextEdit_input_TextChange();
    void CanShu1_CurrentIndexChanged(QString select);
    void CanShu2_CurrentIndexChanged(QString select);
    void CanShu3_CurrentIndexChanged(QString select);
    void CanShu4_CurrentIndexChanged(QString select);
    void CanShu5_CurrentIndexChanged(QString select);
    void CanShu6_CurrentIndexChanged(QString select);
    void Ret_CurrentIndexChanged(QString select);
    void modeCheckBoxstateChanged(int statue);
};

#endif // ASMWIDGET_H

#ifndef TESTFILEWIDGET_H
#define TESTFILEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QGroupBox>
class TestFileWidget : public QWidget
{
    Q_OBJECT
public:
    TestFileWidget(QWidget *parent);

private:
    void setupUI(void);
    void setupSlots(void);

signals:
    void DebugPrintf(QString text);

private slots:
    void bnt_chooseFilePath_clicked();
    void bnt_startConvert_clicked();
    void btn_ConvertUlp_clicked();
    void on_bt_OpenBoot_clicked();
    void on_bt_OpenErom_clicked();
    void on_bt_OpenRO_clicked();
    void btn_ConvertHex_clicked();
    void on_btn_split1200_clicked();

private:
    QGroupBox *setupGroupBox,*nkonwGroupBox;
    QPushButton *bnt_chooseFilePath,*bnt_startConvert,*btn_ConvertUlp,*btn_split1200;
    QLineEdit *lEdit_FilePath;

    QString insertAddFun(const QString &code);
    bool isPotentialFunctionDefinition(const QString &line);
    bool isInsideStructOrArray(const QString &funcDef);

    //分区二
    QLineEdit *lineEdit_OpenBoot, *lineEdit_OpenErom,*lineEdit_RO,*lineEdit_OutPut;
    QPushButton *bt_OpenBoot,*bt_OpenErom,*bt_OpenRO,*btn_ConvertHex;
    QString selectHexFile();
    void mergeHexFiles(const QString &baseFile, const QString &EromFile, const QString &ROFile, const QString &output);
    QMap<quint32, QString> parseHexFile(const QString &filePath, const quint8 type);
};

#endif // TESTFILEWIDGET_H

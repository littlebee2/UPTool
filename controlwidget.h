#ifndef CONTROLWIDGET_H
#define CONTROLWIDGET_H

#include <QWidget>
#include <QGroupBox>
#include <QPlainTextEdit>
#include <QRadioButton>
#include <QPushButton>
#include <QScrollBar>
class controlWidget : public QWidget
{
    Q_OBJECT
public:
    explicit controlWidget(QWidget *parent = nullptr);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    void setupUI(void);
    void setupSlots(void);
    void setupShortcut(void);

private slots:
    void bt_save1Txt_clicked();
    void bt_save2Txt_clicked();
    void bt_compare_clicked();
    void bt_saveUlp_clicked();
    void ptextEdit_input_TextChange();
    void onRadioButtonClicked(int id);
    void ptextEdit_ulp1_TextChange();

signals:
    void SendsaveTxt(int i);
    void sendCompare();
    void sendSaveOpareUlp();

private:
    QGroupBox *convertGroupBox, *fileGroupBox;
    //分区1
    QButtonGroup *group;
    QPlainTextEdit *ptextEdit_input,*ptextEdit_output;
    QRadioButton *rbt_xor,*rbt_negation,*rbt_negationAxor,*rbt_split1,*rbt_split2,*rbt_convert7C10,
    *rbt_convertAarr;

    //分区2
    QPushButton *bt_save1Txt,*bt_save2Txt,*bt_compare,*bt_saveUlp;
    QPlainTextEdit *ptextEdit_ulp1,*ptextEdit_ulp2;
    QScrollBar *shareScrolBar;
    void split1_fun();
    void split2_fun();
    void clearFormatting();
    void compareStringLists();
    void rbt_convert7C10_fun();
    void rbt_convertAarr_fun();
//    void compareStringLists(const QStringList &list1, const QStringList &list2);


public slots:
    void showUlpData(const QStringList &dataList);
    void SplitrowUlpData(QStringList filePaths);
};

#endif // CONTROLWIDGET_H

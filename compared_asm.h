#ifndef COMPARED_ASM_H
#define COMPARED_ASM_H

#include <QObject>
#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QTreeView>
#include <QStandardItemModel>
#include <QPlainTextEdit>
#include <QMap>

struct sQFile
{
    struct Fun
    {
        QString SubFunName;
        QString Text;
        struct Fun *subFun;
    };
    QMap<QString,uint8_t> has_Fun;//已经存在的函数
};


class ComPared_Asm : public QWidget
{
    Q_OBJECT
public:
    explicit ComPared_Asm(QWidget *parent = nullptr);

private:
    void setupUI(void);
    void setupSlots(void);
signals:

private slots:
    void onFunctionClicked();
    void btnConvert_clicked();
    void btnChooseFile1_clicked();
    void btnChooseFile2_clicked();

private:
    //分区1
    QPushButton *btnChooseFile1,*btnChooseFile2;
    QLineEdit *l_ChooseFile1Path,*l_ChooseFile2Path,*l_startFile1,*l_startFile2;
    QPushButton *btnConvert;

    QWidget *centralWidget = nullptr;
    QTreeView *treeView = nullptr;
    QStandardItemModel *medel = nullptr;
    QMap<QString,QString> m_funcPrototype;//缓存原型数据

    //分区2
    QPlainTextEdit *pl_fun1,*pl_fun2;

    void setup_TreeView();
    QByteArray changeKeyProcess(int currentRow);
};

#endif // COMPARED_ASM_H

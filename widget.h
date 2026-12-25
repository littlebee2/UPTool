#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QButtonGroup>
#include <QStackedWidget>
#include "masterwidget.h"
#include "searchkuwidget.h"
#include "asmwidget.h"
#include <QLabel>
#include <QShortcut>
#include "compared_asm.h"
#include "mrk3link.h"
#include "prinwdiget.h"
class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

protected:
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    void setupUI(void);
    void setupSlots(void);
    void addWindow(HWND *hwnd,QString processName, std::wstring lpClassName,  std::wstring lpWindowName);
    void simulateRightClick(int x, int y);
    void simulateleftClick(int x, int y);
    void setupShortcut();

private slots:
    void buttonClicked();  // 导航按钮单击事件

    void RecvCompare(const QString &filePath1, const QString &filePath2);

private:
    //坐标
    QLabel *coordLabel;

    //分区1
    QButtonGroup *btnPartOneGroup;
    //分区2
    QStackedWidget* stackedWidget;
    MasterWidget *masterWidget;
    searchKuwidget *searchkuwidget;
    asmwidget *asmWidget;
    prinwDIGET *printwidget;
    MRK3Link *mrklinkwidget;
//    ComPared_Asm *comparedasmwidget;
//
    HWND externLogic = nullptr;
   // HWND externCompare = nullptr;
};
#endif // WIDGET_H

#include "projectlistwidget.h"
#include "projectcardwidget.h"
#include <QResizeEvent>
#include <QScrollBar>
#include <QDebug>
ProjectListWidget::ProjectListWidget(QWidget *parent) : QListWidget(parent)
{
    //1.流式布局设置
    setViewMode(QListView::ListMode);
    setFlow(QListView::LeftToRight);
    setWrapping(true);
    setResizeMode(QListView::Adjust);

    setSpacing(15);
    setContentsMargins(15,15,15,15);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    //2.交互：启动双击进入工程
    setSelectionMode(QAbstractItemView::SingleSelection);

    //3.底层item样式
    setStyleSheet(R"(
                    QListWidget {background: #F5F5F7; border: none; outline: none; };
                    QListWidget::item {
                        background: #FFFFFF;
                        border: 1px solid #E5E5EA;
                        border-radius: 10px;
                        min-height: 80px;
                    }
                    QListWidget::item:hover { border: 1px solid #007AFF; background: #F0F8FF; }
                    QListWidget::item:selected { background: #E1F0FF; border: 2px solid #007AFF; }
                  )");
}

void ProjectListWidget::loadProjectFromBackend(const QStringList &projectCodes)
{
    //1.清空旧数据
    clearAllSafely();

    //2.遍历后端数据，生成卡片
    for(const QString &code : projectCodes)
    {
        //数据校验
        if(code.length() > 5)
        {
            qWarning() << "警告: 接收到非法的工程编号,已跳过: " << code;
            continue;
        }
        QListWidgetItem *item = new QListWidgetItem();
        item->setSizeHint(gridSize());
        addItem(item);

        ProjectCardwidget *card = new ProjectCardwidget(code);
        setItemWidget(item, card);
    }
}

QString ProjectListWidget::getSelectedProjectCode() const
{
    QListWidgetItem *item = currentItem();
    if(!item)
    {
        return "";
    }

    ProjectCardwidget *card = qobject_cast<ProjectCardwidget*>(itemWidget(item));
    return card ? card->projectCode() : "";
}

void ProjectListWidget::resizeEvent(QResizeEvent *event)
{
    QListWidget::resizeEvent(event);

    int left, top, right, bottom;
    getContentsMargins(&left, &top, &right, &bottom);

    int scrollBarWidth = 0;
    if(verticalScrollBar() && verticalScrollBar()->isVisible())
    {
        scrollBarWidth = verticalScrollBar()->width();
    }

    int availableWidth = width() - left - right - scrollBarWidth - 3 * spacing();
    int itemWidth = qMax(availableWidth / 4, 120);
    int itemHeight = 100;

    setGridSize(QSize(itemWidth, itemHeight));

    for(int i = 0; i < count(); ++i)
    {
        item(i)->setSizeHint(QSize(itemWidth,itemHeight));
    }
}

void ProjectListWidget::clearAllSafely()
{
    for(int i = 0; i < count(); ++i)
    {
        QListWidgetItem *item = this->item(i);
        QWidget *w = itemWidget(item);
        if(w)
        {
            removeItemWidget(item);
            delete w;
        }
    }
    clear();
}

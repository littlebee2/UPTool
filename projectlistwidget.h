#ifndef PROJECTLISTWIDGET_H
#define PROJECTLISTWIDGET_H

#include <QListWidget>

class ProjectListWidget : public QListWidget
{
    Q_OBJECT
public:
    explicit ProjectListWidget(QWidget *parent = nullptr);

    //核心API：从后端加载数据(传入五位数工程名列表)
    void loadProjectFromBackend(const QStringList &projectCodes);

    //获取当前选中的工程名
    QString getSelectedProjectCode() const;

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    //内部方法：安全情况列表(防止内存泄漏)
    void clearAllSafely();

};

#endif // PROJECTLISTWIDGET_H

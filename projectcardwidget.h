#ifndef PROJECTCARDWIDGET_H
#define PROJECTCARDWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

class ProjectCardwidget : public QWidget
{
    Q_OBJECT
public:
    explicit ProjectCardwidget(const QString &projectCode, QWidget *parent = nullptr);

    QString projectCode() const;
    void setProjectCode(const QString &Code);

signals:
    void deleteClicked();//内部删除按钮点击信号

private:
    QLabel *m_label;
    QString m_projectCode;//五位数的工程名

};

#endif // PROJECTCARDWIDGET_H

#include "projectcardwidget.h"

ProjectCardwidget::ProjectCardwidget(const QString &projectCode, QWidget *parent)
    : QWidget(parent), m_projectCode(projectCode)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10,10,10,10);
    layout->setAlignment(Qt::AlignCenter);

//    //提示文本
//    QLabel *title = new QLabel("工程编号", this);
//    title->setContentsMargins(10,10,10,10);
//    title->setAlignment(Qt::AlignCenter);

    m_label = new QLabel(projectCode,this);
    m_label->setStyleSheet("font-size: 24px; font-weight: bold; color: #007aff; font-family: 'Consolas', 'Courier New', monospace;");
    m_label->setAlignment(Qt::AlignCenter);

//    layout->addWidget(title);
    layout->addWidget(m_label);

    //背景透明，让底层item的样式透显出来
    setAttribute(Qt::WA_TranslucentBackground);
    setStyleSheet("background: transparent;");
}

QString ProjectCardwidget::projectCode() const
{
    return m_projectCode;
}

void ProjectCardwidget::setProjectCode(const QString &Code)
{
    m_projectCode = Code;
    m_label->setText(Code);
}

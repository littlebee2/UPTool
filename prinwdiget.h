#ifndef PRINWDIGET_H
#define PRINWDIGET_H

#include <QWidget>
#include "qcustomplot.h"
class prinwDIGET : public QWidget
{
    Q_OBJECT
public:
    explicit prinwDIGET(QWidget *parent = nullptr);
    void clearPlotData();

public slots:
    void updateData(const QByteArray &dat);


private:
    void setupUI();


    QComboBox *rangCanKao;
    QCustomPlot *customPlot;
    int pointCount;//记录当前数据点的个数
};

#endif // PRINWDIGET_H

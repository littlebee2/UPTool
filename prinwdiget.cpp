#include "prinwdiget.h"
#include "QHBoxLayout"
#include <QtMath>
prinwDIGET::prinwDIGET(QWidget *parent)
    : QWidget(parent), pointCount(0)
{
    setupUI();
//    QByteArray data;
//    for(int i=0; i < 50; i++)
//    {
//        updateData(data);
//    }
}

void prinwDIGET::updateData(const QByteArray &data)
{
    pointCount++; // 数据点个数 +1
    if(data.length() == 12 && static_cast<uint8_t>(data.at(0xB)) == 0xFE)
    {
        uint16_t nosiy = static_cast<uint16_t>((static_cast<uint8_t>(data[1]) << 8) | (static_cast<uint8_t>(data[0])));

        uint8_t ch1_range = static_cast<uint8_t>( data[2]);
        uint16_t ch1_adc = static_cast<uint16_t>((static_cast<uint8_t>(data[4]) << 8) | (static_cast<uint8_t>(data[3])));

        uint8_t ch2_range = static_cast<uint8_t>( data[5]);
        uint16_t ch2_adc = static_cast<uint16_t>((static_cast<uint8_t>(data[7]) << 8) | (static_cast<uint8_t>(data[6])));

        uint8_t ch3_range = static_cast<uint8_t>( data[8]);
        uint16_t ch3_adc = static_cast<uint16_t>((static_cast<uint8_t>(data[0xA]) << 8) | (static_cast<uint8_t>(data[9])));

        if(rangCanKao->currentText() == "No")
        {
            customPlot->graph(0)->addData(pointCount, ch1_adc);
            customPlot->graph(1)->addData(pointCount, ch2_adc);
            customPlot->graph(2)->addData(pointCount, ch3_adc);
        }
        else
        {
            uint16_t tmp_adc;
            uint8_t RefRange = rangCanKao->currentText().toUInt();
            tmp_adc =  RefRange > ch1_range ? (ch1_adc * qPow(8, (RefRange - ch1_range))) : (ch1_adc / qPow(8, (ch1_range - RefRange)));
            customPlot->graph(0)->addData(pointCount, tmp_adc);

            tmp_adc =  RefRange > ch2_range ? (ch2_adc * qPow(8, (RefRange - ch2_range))) : (ch2_adc / qPow(8, (ch2_range - RefRange)));
            customPlot->graph(1)->addData(pointCount, tmp_adc);

            tmp_adc =  RefRange > ch3_range ? (ch3_adc * qPow(8, (RefRange - ch3_range))) : (ch3_adc / qPow(8, (ch3_range - RefRange)));
            customPlot->graph(2)->addData(pointCount, tmp_adc);
        }
    }
////    pointCount++; // 数据点个数 +1

//        // 模拟生成一个带有正弦波动和随机噪声的数值 (范围大概在 20 ~ 35 之间)
//        double value = 25.0 + 5.0 * qSin(pointCount * 0.1) + (qrand() % 100) / 50.0;

//        // 添加数据到 graph (key 为点个数，value 为数值)
//    customPlot->graph(0)->addData(pointCount, value);
    if (pointCount > 60)
    {
        customPlot->xAxis->setRange(pointCount - 60, pointCount);
    }
    else
    {
        customPlot->xAxis->setRange(0, 60);
    }

    // 触发重绘
    customPlot->replot();
}

void prinwDIGET::clearPlotData()
{
    customPlot->clearGraphs();
    customPlot->replot();
}

void prinwDIGET::setupUI()
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setContentsMargins(0,0,0,0);

    rangCanKao = new QComboBox();
    rangCanKao->addItems({"No", "5", "4", "3","2", "1"});
    layout->addWidget(rangCanKao,1);
    //1.创建
    customPlot = new QCustomPlot(this);
    layout->addWidget(customPlot,15);
    //2.整体设置
//    customPlot->setMinimumWidth(800);
    customPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);

    //3.设置标题
    QCPTextElement *title = new QCPTextElement(customPlot, "动态实时数据监测", QFont("Microsoft YaHei", 14, QFont::Bold));
    title->setTextColor(Qt::white);
    title->setMargins(QMargins(0, 10, 0, 10));
    customPlot->plotLayout()->insertRow(0);
    customPlot->plotLayout()->addElement(0, 0, title);

    //4.设置整体背景色：蓝色渐变 (使用 ObjectBoundingMode 使其自适应窗口大小)
    QLinearGradient gradient(QPointF(0, 0), QPointF(0, 1));
    gradient.setCoordinateMode(QGradient::ObjectBoundingMode);
    gradient.setColorAt(0, QColor(50, 100, 150));
    gradient.setColorAt(1, QColor(0, 50, 100));
    customPlot->setBackground(QBrush(gradient));
    //5.设置 X 轴 (个数/序号轴)
    QCPAxis *keyAxis = customPlot->xAxis;
    keyAxis->setLabel("数据点序号"); // 可选：添加X轴标题
    keyAxis->setLabelFont(QFont("Microsoft YaHei", 10));
    keyAxis->setLabelColor(Qt::white);

    keyAxis->setBasePen(QPen(Qt::white));
    keyAxis->setPadding(10);
    keyAxis->setRange(0, 60); // 初始显示 0 到 60 个点

    keyAxis->setTicks(true);
    keyAxis->setSubTicks(false);
    keyAxis->setTickLength(0, 4);
    keyAxis->setTickPen(QPen(Qt::white));

    // 使用默认的 Ticker，它会自动显示整洁的整数刻度
    QSharedPointer<QCPAxisTicker> ticker(new QCPAxisTicker);
    ticker->setTickCount(6); // 大约显示 6 个主刻度
    keyAxis->setTicker(ticker);

    keyAxis->setTickLabels(true);
    keyAxis->setTickLabelFont(QFont("Microsoft YaHei", 10));
    keyAxis->setTickLabelColor(Qt::white);
    keyAxis->setTickLabelRotation(0); // 整数不需要旋转

    // X 轴网格线
    keyAxis->grid()->setVisible(true);
    keyAxis->grid()->setSubGridVisible(false);
    keyAxis->grid()->setPen(QPen(QColor(130, 130, 130), 0, Qt::SolidLine));

    // 3. 设置 Y 轴 (数值轴)
    QCPAxis *valueAxis = customPlot->yAxis;
    valueAxis->setLabel("数值");
    valueAxis->setLabelFont(QFont("Microsoft YaHei", 12));
    valueAxis->setLabelColor(Qt::white);
    valueAxis->setRange(0, 50);
    valueAxis->ticker()->setTickCount(6);

    valueAxis->setBasePen(QPen(Qt::white));
    valueAxis->setPadding(10);
    valueAxis->setTicks(true);
    valueAxis->setSubTicks(true);
    valueAxis->setTickLength(4, 0);
    valueAxis->setSubTickLength(2, 0);
    valueAxis->setTickPen(QPen(Qt::white));
    valueAxis->setSubTickPen(QPen(Qt::white));

    valueAxis->setTickLabels(true);
    valueAxis->setTickLabelFont(QFont("Microsoft YaHei", 10));
    valueAxis->setTickLabelColor(Qt::white);

    // Y 轴网格线
    valueAxis->grid()->setVisible(true);
    valueAxis->grid()->setSubGridVisible(false);
    valueAxis->grid()->setPen(QPen(QColor(130, 130, 130), 0, Qt::SolidLine));

    // 4. 添加图表 (Graph)
    QCPGraph *graph = customPlot->addGraph();
    // 设置平滑曲线 (注意: setSmooth 需要 QCustomPlot 2.1.0 及以上版本)
//    graph->setSmooth(true);

    // 设置线条画笔 (橙黄色)
    QPen pen(QColor(0, 255, 255));
    pen.setWidth(3);
    pen.setStyle(Qt::SolidLine);
    graph->setPen(pen);

    QCPGraph *graph1 = customPlot->addGraph();
    // 设置线条画笔 (橙黄色)
    QPen pen1(QColor(255, 165, 0));
    pen1.setWidth(3);
    pen1.setStyle(Qt::SolidLine);
    graph1->setPen(pen1);

    QCPGraph *graph2 = customPlot->addGraph();
    // 设置线条画笔 (橙黄色)
    QPen pen2(QColor(50, 255, 100));
    pen2.setWidth(3);
    pen2.setStyle(Qt::SolidLine);
    graph2->setPen(pen2);
    // 设置画刷 (曲线下方的渐变填充)
//    QLinearGradient graphGradient(QPointF(0, 0), QPointF(0, 1));
//    graphGradient.setCoordinateMode(QGradient::ObjectBoundingMode);
//    graphGradient.setColorAt(0, QColor(250, 170, 20, 200)); // 顶部半透明
//    graphGradient.setColorAt(1, QColor(250, 170, 20, 20));  // 底部更透明
//    graph->setBrush(QBrush(graphGradient));
}

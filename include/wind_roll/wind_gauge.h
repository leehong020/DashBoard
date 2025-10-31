#ifndef WIND_GAUGE_H
#define WIND_GAUGE_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "wind_rose_widget.h"
#include "roll_gauge_widget.h"

/**
 * @brief WindGauge —— 综合风向、风速、横滚角仪表
 *
 * 结构：
 *  ├── 上方 QLabel("WIND")
 *  ├── 中间 WindRoseWidget
 *  ├── 下方 DIRECTION + SPEED + ROLL 数值
 *  └── 最底部 RollGaugeWidget 半圆仪表
 */
class WindGauge : public QWidget
{
    Q_OBJECT
public:
    explicit WindGauge(QWidget *parent = nullptr);

    void setDirection(double dirDeg);
    void setSpeed(double spd);
    void setRoll(double deg); // 新增：设置横滚角

private:
    QLabel *titleLabel;

    QLabel *dirLabel;
    QLabel *spdLabel;
    QLabel *rollLabel;

    QLabel *dirValueLabel;
    QLabel *spdValueLabel;
    QLabel *rollValueLabel;

    WindRoseWidget *windRose;
    RollGaugeWidget *rollGauge;

    double direction;
    double speed;
    double roll;

    void setupLayout();
    void updateLabels();
};

#endif // WIND_GAUGE_H

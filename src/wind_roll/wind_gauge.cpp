#include "wind_roll/wind_gauge.h"
#include <QFont>
#include <QDebug>
#include <QPalette>
#include <QSpacerItem>

/**
 * @brief WindGauge 构造函数
 * 综合风向 / 风速 + 横滚角仪表
 */
WindGauge::WindGauge(QWidget *parent)
    : QWidget(parent),
    direction(0.0),
    speed(0.0),
    roll(0.0)
{
    setupLayout();

    // 设置背景纯黑
    setStyleSheet("background-color: rgb(0, 0, 0);");

    //设置扩张策略
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    // 设定最小显示尺寸，防止布局被压扁
    // setMinimumSize(200, 600);
}

/**
 * @brief 初始化布局与控件
 */
void WindGauge::setupLayout()
{
    // ==== 上方 WIND 标签 ====
    titleLabel = new QLabel("WIND", this);
    titleLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    titleLabel->setStyleSheet("color: white; font: bold 18px 'Arial';");

    // ==== 中间风玫瑰组件 ====
    windRose = new WindRoseWidget(this);
    windRose->setMinimumSize(200, 200);
    windRose->setAutoFillBackground(false);

    // ==== 下方标签与数值 ====
    QFont labelFont("Arial", 20, QFont::Bold);
    QFont valueFont("Arial", 25, QFont::Bold);

    dirLabel = new QLabel("WDIR", this);
    spdLabel = new QLabel("WSPD", this);
    rollLabel = new QLabel("ROLL", this);

    dirValueLabel = new QLabel("--°", this);
    spdValueLabel = new QLabel("-- m/s", this);
    rollValueLabel = new QLabel("--°", this);

    for (auto lbl : {dirLabel, spdLabel, rollLabel}) {
        lbl->setFont(labelFont);
        lbl->setStyleSheet("color: white;");
    }
    // 单独修改 ROLL 标签颜色为淡蓝色
    rollLabel->setStyleSheet("color: rgb(100,150,255)");

    for (auto val : {dirValueLabel, spdValueLabel, rollValueLabel}) {
        val->setFont(valueFont);
        val->setStyleSheet("color: white;");
    }

    // ==== DIRECTION 一列 ====
    QVBoxLayout *dirCol = new QVBoxLayout();
    dirCol->addWidget(dirLabel, 0, Qt::AlignLeft);
    dirCol->addWidget(dirValueLabel, 0, Qt::AlignLeft);
    dirCol->addWidget(rollLabel, 0, Qt::AlignLeft);
    dirCol->setSpacing(20);

    // ==== SPEED 一列 ====
    QVBoxLayout *spdCol = new QVBoxLayout();
    spdCol->addWidget(spdLabel, 0, Qt::AlignRight);
    spdCol->addWidget(spdValueLabel, 0, Qt::AlignRight);
    spdCol->addWidget(rollValueLabel, 0, Qt::AlignRight);
    spdCol->setSpacing(20);

    // ==== DIRECTION / SPEED / ROLL行 ====
    QHBoxLayout *infoRow = new QHBoxLayout();
    infoRow->addLayout(dirCol);
    infoRow->addStretch(); // 自动伸缩空白
    infoRow->addLayout(spdCol);
    infoRow->setContentsMargins(15, 0, 15, 0);
    infoRow->setSpacing(10);

    // ==== ROLL 半圆仪表 ====
    rollGauge = new RollGaugeWidget(this);
    rollGauge->setMinimumHeight(120);

    // ==== 主布局 ====
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(titleLabel, 0, Qt::AlignLeft);
    mainLayout->addWidget(windRose, 5);          // 风向盘部分占比
    mainLayout->addSpacing(3);
    mainLayout->addLayout(infoRow, 3);           // 信息区占比
    mainLayout->addSpacing(5);
    mainLayout->addWidget(rollGauge, 2, Qt::AlignHCenter); // Roll 仪表居中
    mainLayout->setContentsMargins(15, 10, 15, 10);
    mainLayout->setSpacing(5);

    setLayout(mainLayout);
}

/**
 * @brief 设置风向（度）
 */
void WindGauge::setDirection(double dirDeg)
{
    direction = dirDeg;
    updateLabels();
    windRose->setTrueDirectionDeg(direction);
}

/**
 * @brief 设置风速（m/s）
 */
void WindGauge::setSpeed(double spd)
{
    speed = spd;
    updateLabels();
}

/**
 * @brief 设置横滚角（度）
 */
void WindGauge::setRoll(double deg)
{
    roll = fabs(deg);
    updateLabels();
    rollGauge->setRollDeg(deg);
}

/**
 * @brief 刷新标签文字显示
 */
void WindGauge::updateLabels()
{
    dirValueLabel->setText(QString::number(direction, 'f', 1) + QChar(0x00B0));
    spdValueLabel->setText(QString::number(speed, 'f', 1) + " m/s");
    rollValueLabel->setText(QString::number(roll, 'f', 2) + QChar(0x00B0));
}

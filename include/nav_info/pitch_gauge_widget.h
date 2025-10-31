#pragma once

#include <QWidget>

/**
 * @brief PitchGaugeWidget —— 俯仰角仪表控件
 *
 * 功能说明：
 *  - 左下角标题“PITCH”；
 *  - 右上角显示当前俯仰角值；
 *  - 中部绘制右侧半圆弧刻度（范围 -15° ~ +15°）；
 *  - 显示刻度 -15/-10/-5/0/5/10/15（仅 0 和 ±10 标数字）；
 *  - 白色三角形指针随 pitch_ 动态转动；
 *  - 可自适应大小缩放；
 *  - 自动抗锯齿绘制。
 */
class PitchGaugeWidget : public QWidget {
    Q_OBJECT

public:
    explicit PitchGaugeWidget(QWidget* parent = nullptr);

    /**
     * @brief 设置俯仰角值
     * @param val 范围 [-15°, +15°]
     * 调用后自动触发重绘。
     */
    void setPitch(double val);

protected:
    void paintEvent(QPaintEvent*) override;

private:
    double pitch_ = 0.0; ///< 当前俯仰角值（单位°）

    // 工具函数：物理角 (-15~15) 映射到弧角 (-60~60)
    static inline double arcDegFromPhys(double physDeg) {
        return physDeg * 4.0;
    }
};

#pragma once
#include <QWidget>

/**
 * @brief RollGaugeWidget —— 横滚角指示器
 *
 * 显示范围：-25° ~ +25°
 *  - 中间为 0°，左右对称；
 *  - 每隔 5° 有细刻度，每隔 10° 有长刻度与数字；
 *  - 绿色倒三角指针表示当前横滚角；
 *  - 自动保持底部显示位置，不会被压缩或挤出窗口；
 */
class RollGaugeWidget : public QWidget {
    Q_OBJECT

public:
    explicit RollGaugeWidget(QWidget* parent = nullptr);
    ~RollGaugeWidget() override = default;

    /**
     * @brief 外部接口：设置横滚角度（单位：度）
     * @param deg 范围建议为 [-25°, +25°]
     */
    void setRollDeg(double deg) { roll_deg_ = deg; update(); }

protected:
    /**
     * @brief Qt 绘制事件
     * 所有绘图操作（弧线、刻度、指针等）均在此执行。
     */
    void paintEvent(QPaintEvent*) override;

    /**
     * @brief 提供推荐显示尺寸（避免被压缩成 0）
     * Qt 在计算布局时会优先参考此尺寸。
     */
    QSize sizeHint() const override;

    /**
     * @brief 提供最小显示尺寸（防止被完全挤没）
     */
    QSize minimumSizeHint() const override;

private:
    double roll_deg_{0.0};  ///< 当前横滚角（度）

    // ========== 辅助函数 ==========
    /**
     * @brief 根据圆心坐标与角度计算圆周点
     */
    static QPointF pointOnCirclePhi(const QPointF& c, double r, double phi_deg);

    /**
     * @brief 将 roll 角度值（-25° ~ +25°）映射到弧线角度（235° ~ 305°）
     */
    static double valueToArcPhi(double v);
};

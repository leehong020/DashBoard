#include "wind_roll/roll_gauge_widget.h"
#include <QPainter>
#include <QtMath>

namespace {
// 改进后的弧线范围：更宽的半圆（200° ~ 340°）
constexpr double kArcStartPhi = 200.0;
constexpr double kArcEndPhi   = 340.0;
} // namespace

// ============================================================
// 构造函数
// ============================================================
RollGaugeWidget::RollGaugeWidget(QWidget* parent) : QWidget(parent)
{
    // 禁止父控件重复绘制背景（提升性能）
    setAttribute(Qt::WA_OpaquePaintEvent);

    // 宽度可扩展，高度保持合理比例（防止被压扁）
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    // 设置最小高度，防止在布局中被压没
    setMinimumHeight(120);
}

// ============================================================
// 计算圆上指定角度的点
// ============================================================
QPointF RollGaugeWidget::pointOnCirclePhi(const QPointF& c, double r, double phi_deg)
{
    const double rad = qDegreesToRadians(phi_deg);
    // Qt坐标系：x 向右为正，y 向下为正
    return { c.x() + r * std::cos(rad), c.y() - r * std::sin(rad) };
}

// ============================================================
// 将roll值(-25°~+25°)映射到弧线角(200°~340°)
// ============================================================
double RollGaugeWidget::valueToArcPhi(double v)
{
    if (v < -25.0) v = -25.0;
    if (v >  25.0) v =  25.0;
    double t = (v + 25.0) / 50.0; // -25 → 0，0 → 0.5，+25 → 1
    return kArcStartPhi + (kArcEndPhi - kArcStartPhi) * t;
}

// ============================================================
// 绘制事件：核心绘图逻辑
// ============================================================
void RollGaugeWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.fillRect(rect(), QColor(0, 0, 0));  // 背景纯黑
    p.setRenderHint(QPainter::Antialiasing, true); // 抗锯齿平滑线条

    // ===================== 1. 确定几何区域 =====================
    QRectF rc = rect().adjusted(20, 10, -20, -10); // 保留边距
    double r = qMin(rc.width() * 0.80, rc.height() * 1.1)*0.9; // 增大比例
    QPointF C(rc.center().x(), rc.bottom() - r * 1.2);    // 上移圆心，避免贴底

    // ===================== 2. 绘制主弧 =====================
    p.setPen(QPen(QColor(200, 210, 220), 2));
    QPointF prev = pointOnCirclePhi(C, r, kArcStartPhi);
    for (double phi = kArcStartPhi + 1.0; phi <= kArcEndPhi; phi += 1.0) {
        QPointF cur = pointOnCirclePhi(C, r, phi);
        p.drawLine(prev, cur);
        prev = cur;
    }

    // ===================== 3. 绘制刻度与数字 =====================
    const double majorLen = r * 0.08;  // 主刻度长度
    const double minorLen = r * 0.04;  // 副刻度长度
    const double labelOff = 24.0;      // 数字距弧线偏移

    for (int v = -25; v <= 25; v += 5) {
        double phi = valueToArcPhi(v);
        QPointF A = pointOnCirclePhi(C, r, phi);
        QPointF B = pointOnCirclePhi(C, r - ((v % 10 == 0) ? majorLen : minorLen), phi);

        // 绘制刻度线
        p.setPen(QPen(QColor(220, 220, 220), (v % 10 == 0) ? 2 : 1));
        p.drawLine(A, B);

        // 仅显示 -20、-10、0、10、20
        if (v == 0 || v == 10 || v == -10 || v == 20 || v == -20) {
            QString txt = QString::number(std::abs(v));
            QPointF T = pointOnCirclePhi(C, r + labelOff, phi);

            p.setPen(QPen(QColor(230, 230, 230), 2));
            QFont f = p.font();
            f.setPointSize(16);
            f.setBold(true);
            p.setFont(f);

            p.drawText(QRectF(T.x() - 18, T.y() - 12, 36, 24),
                       Qt::AlignCenter, txt);
        }
    }

    // ===================== 4. 绘制绿色倒三角指针 =====================
    double phi_val = valueToArcPhi(roll_deg_);
    double tip_radius = r - majorLen * 1.4;  // 指针距离弧线略近
    QPointF tip = pointOnCirclePhi(C, tip_radius, phi_val);
    double rad = qDegreesToRadians(phi_val);

    // 三角方向向量
    QPointF tangent(-std::sin(rad), -std::cos(rad)); // 切线方向
    QPointF inward(-std::cos(rad),  std::sin(rad));  // 指向圆心方向

    // 放大指针
    double base_half = r * 0.08;
    double height    = r * 0.12;

    QPointF baseC = tip + inward * height;
    QPointF L = baseC - tangent * base_half;
    QPointF R = baseC + tangent * base_half;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 255, 0));
    QPolygonF tri; tri << tip << L << R;
    p.drawPolygon(tri);
}

// ============================================================
// 推荐与最小尺寸
// ============================================================
QSize RollGaugeWidget::sizeHint() const
{
    // 推荐更大尺寸，让风仪表比例协调
    return QSize(400, 160);
}

QSize RollGaugeWidget::minimumSizeHint() const
{
    return QSize(220, 100);
}

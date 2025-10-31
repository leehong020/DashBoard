#include "nav_info/pitch_gauge_widget.h"
#include <QPainter>
#include <QtMath>
#include <QFontMetrics>
#include <QPolygonF>

// ============================================================
// 构造函数
// ============================================================
PitchGaugeWidget::PitchGaugeWidget(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_OpaquePaintEvent);
    // setMinimumSize(200, 220);    // 保证仪表不会被压缩太小
    setPitch(10.0);              // 默认显示一个非零角度便于观察
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

// ============================================================
// 设置俯仰角值
// ============================================================
void PitchGaugeWidget::setPitch(double val)
{
    // 限幅防止超出 ±15°
    if (val < -15.0) val = -15.0;
    if (val >  15.0) val =  15.0;
    pitch_ = val;
    update(); // 触发重新绘制
}

// ============================================================
// 绘制事件（核心绘制逻辑）
// ============================================================
void PitchGaugeWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.fillRect(rect(), Qt::black); // 背景填充黑色

    const int w = width();
    const int h = height();

    //------------------------- [1] 绘制标题与数值 -------------------------
    QFont f("Microsoft YaHei");
    f.setBold(true);

    // ---- 左上角：蓝色标题 ----
    f.setPointSize(20);
    p.setFont(f);
    p.setPen(QColor(100, 150, 255));
    const int textTop = 45;     // 标题顶部偏移
    const int textLeft = 25;    // 标题左侧偏移
    p.drawText(textLeft-25, textTop, "PITCH");

    // ---- 右上角：白色数值 ----
    f.setPointSize(25);
    p.setFont(f);
    p.setPen(Qt::white);
    const QString valText = QString::number(fabs(pitch_), 'f', 2) + QString::fromUtf8("°");
    QFontMetrics fm(f);
    const int valX = w - fm.horizontalAdvance(valText);
    const int valY = 55;   // 数值垂直位置
    p.drawText(valX, valY-5, valText);



    // ------------------------- [2] 圆弧参数设置 -------------------------
    // 控制圆心与半径，让弧更大且位置居中
    const QPointF center(w * 0.35, h * 0.60);   // 圆心位置（略靠左）
    const double radius = qMin(w, h) * 0.440;    // 放大半径（原 0.42 → 0.55）

    p.setPen(QPen(Qt::white, 2));
    const QRectF arcRect(center.x() - radius, center.y() - radius,
                         radius * 2.0, radius * 2.0);
    p.drawArc(arcRect, (-60) * 16, 120 * 16);   // 绘制右侧 120° 弧

    // ------------------------- [3] 绘制刻度 -------------------------
    QPen tickPen(Qt::white);
    tickPen.setWidth(2);
    p.setPen(tickPen);

    for (int phys = -15; phys <= 15; phys += 5) {
        const double degA = arcDegFromPhys(phys);
        const double radA = qDegreesToRadians(degA);

        // 主/次刻度长度
        const double tickLen = (std::abs(phys) % 10 == 0) ? 22.0 : 14.0;
        const QPointF outer(center.x() + radius * std::cos(radA),
                            center.y() - radius * std::sin(radA));
        const QPointF inner(center.x() + (radius - tickLen) * std::cos(radA),
                            center.y() - (radius - tickLen) * std::sin(radA));
        p.drawLine(outer, inner);

        // ---- 绘制数字 (0, ±10) ----
        if (phys == 0 || std::abs(phys) == 10) {
            const QString label = QString::number(std::abs(phys));
            QFont small("Microsoft YaHei", 14, QFont::Bold);
            p.setFont(small);
            const double textR = radius + 20;  // 数字距离弧的距离
            const QPointF tpos(center.x() + textR * std::cos(radA),
                               center.y() - textR * std::sin(radA));
            const QRectF tb(tpos.x() - 12.0, tpos.y() - 12.0, 24.0, 24.0);
            p.drawText(tb, Qt::AlignCenter, label);
            p.setPen(tickPen);
        }
    }

    // ------------------------- [4] 绘制白色三角指针 -------------------------
    const double degPtr = arcDegFromPhys(pitch_);  // 当前俯仰角映射的弧角
    const double radPtr = qDegreesToRadians(degPtr);

    // 单位方向向量
    const QPointF radial ( std::cos(radPtr), -std::sin(radPtr) );
    const QPointF tangent( -std::sin(radPtr), -std::cos(radPtr) );

    // 指针几何尺寸（整体放大）
    const double tipInset    = 20.0;   // 尖端距弧线内缩距离
    const double arrowLength = 18.0;   // 指针长度
    const double arrowWidth  = 20.0;   // 指针宽度

    // 尖端：在弧线内侧
    const QPointF tip = center + radial * (radius - tipInset);
    // 底边中心：沿半径向内退
    const QPointF baseCenter = tip - radial * arrowLength;
    // 底边两端
    const QPointF halfSpan = tangent * (arrowWidth * 0.5);
    const QPointF leftPt   = baseCenter + halfSpan;
    const QPointF rightPt  = baseCenter - halfSpan;

    QPolygonF tri; tri << tip << leftPt << rightPt;
    p.setBrush(Qt::white);
    p.setPen(Qt::NoPen);
    p.drawPolygon(tri);
}

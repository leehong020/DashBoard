#include <QApplication>
#include <QTimer>
#include <QtMath>
#include "main_window.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow w;
    w.setWindowTitle("Ship Dashboard Control Center");
    w.show();

    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&]() {
        static double t = 0.0;
        t += 0.1;

        // =============================
        // 风仪表（平滑）
        // =============================
        double windDir = fmod(t * 30.0, 360.0);
        double windSpd = 6.0 + 2.0 * sin(qDegreesToRadians(t * 40));
        double roll    = 30.0 * sin(qDegreesToRadians(t * 80));
        w.updateWind(windDir, windSpd, roll);

        // =============================
        // 导航信息（平滑）
        // =============================
        double lat   = 100.12 + 1.0 * sin(qDegreesToRadians(t * 15));
        double lon   = 120.56 + 1.0 * cos(qDegreesToRadians(t * 15));
        double alt   = 10.0 + 3.0 * sin(qDegreesToRadians(t * 50));
        double cog   = fmod(t * 15.0, 360.0);
        double sog   = 8.0 + 0.8 * sin(qDegreesToRadians(t * 30));
        double pitch = 15.0 * sin(qDegreesToRadians(t * 50 + 45));
        w.updateNav(lat, lon, alt, cog, sog, pitch);

        // =============================
        // 引擎系统（突变测试）
        // =============================

        // 用数组制造“跳变”的大幅度变化
        static QVector<double> thrustPattern = {0, 120, -80, 50, -100, 30, -50, 100, 0};
        static int idx = 0;

        double order_port  = thrustPattern[idx];
        double order_stbd  = thrustPattern[(idx + 4) % thrustPattern.size()]; // 右侧交错变化

        // Rudder 突变
        static QVector<double> rudderPattern = {0, 40, -40, 20, -25, 40, -30, 0};
        double rudder_port = rudderPattern[idx % rudderPattern.size()];
        double rudder_stbd = -rudder_port;

        idx = (idx + 1) % thrustPattern.size(); // 循环取值

        w.updateEngines(order_port, rudder_port, order_stbd, rudder_stbd);

        // =============================
        // 推进系统（保持平滑）
        // =============================
        double bowThrust   = 10.0 * sin(qDegreesToRadians(t * 80));
        double accel       = 1.2 * sin(qDegreesToRadians(t * 90));
        double sternThrust = 10.0 * cos(qDegreesToRadians(t * 80));

        w.updatePropulsion(bowThrust, sog, sternThrust);
        w.updateSpeedAndRudder(accel, sog, rudder_port, rudder_stbd);

        // Debug 输出
        qDebug() << "[TEST Jump] Port:" << order_port << "Stbd:" << order_stbd;
    });

    timer.start(800); // 10Hz, 每次跳变
    return app.exec();
}

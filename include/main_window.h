#pragma once
#include <QMainWindow>
#include <QComboBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QLabel>
#include "dashboard.h"
#include "wave_config_dialog.h"

/**
 * @brief MainWindow —— 主程序窗口
 *
 * 功能：
 * 1️顶部包含一个船只选择下拉框（boat1/boat2/boat3）
 * 2️一个“波浪参数设置”按钮（点击弹出对话框）
 * 3️下方嵌入 DashBoard 仪表盘控件
 * 4️内部变量保存当前选中船只 currentBoat_
 * 5️对外提供解耦的仪表更新接口（updateWind 等）
 */
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

    // =====================================================
    // Dashboard 数据更新接口（供外部模块调用，解耦 Dashboard）
    // =====================================================
    void updateWind(double direction, double speed, double roll);
    void updateNav(double lat, double lon, double alt,
                   double cog, double sog, double pitch);
    void updateEngines(double portOrder, double portRudder,
                       double stbdOrder, double stbdRudder);
    void updatePropulsion(double bowThrust, double mainSpeed, double sternThrust);
    void updateSpeedAndRudder(double accel, double mainSpeed,
                              double rudder_port, double rudder_stbd);

private slots:
    void onBoatChanged(const QString& name);          // 当切换船只时触发
    void onOpenWaveConfig();                          // 打开波浪参数配置对话框
    void onWaveConfigChanged(const WaveConfig& cfg);  // 接收配置变化信号

private:
    // =====================================================
    //  成员变量
    // =====================================================
    QString currentBoat_;         // 当前选中船只（例如 "boat1"）
    WaveConfig currentWaveConfig_; // 当前波浪参数配置

    QComboBox* boatSelector_;     // 下拉框组件
    QPushButton* waveConfigBtn_;  // 打开波浪配置对话框按钮
    DashBoard* dashboard_;        // 仪表盘组件
};

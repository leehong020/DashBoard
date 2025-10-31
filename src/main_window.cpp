#include "main_window.h"
#include <QVBoxLayout>
#include <QStatusBar>
#include <QDebug>
#include <QLabel>
#include <QMessageBox>

/**
 * @brief MainWindow 构造函数
 */
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Ship Dashboard Control Center");
    resize(1600, 900);

    // ========== 顶部控制栏 ==========
    QWidget* topBar = new QWidget(this);
    auto* topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(10, 5, 10, 5);  // 左右10px，上下5px间距
    topLayout->setSpacing(20);

    QLabel* boatLabel = new QLabel("当前控制船只:", topBar);
    boatLabel->setStyleSheet("color: black; font-size: 15px;");

    boatSelector_ = new QComboBox(topBar);
    boatSelector_->addItems({"boat1", "boat2", "boat3"});
    boatSelector_->setStyleSheet(R"(
        QComboBox {
            background-color: white;
            color: black;
            border: 1px solid #888;
            padding: 2px 6px;
        }
        QComboBox QAbstractItemView {
            background-color: white;
            selection-background-color: #0078d7;
            color: black;
        }
    )");

    connect(boatSelector_, &QComboBox::currentTextChanged,
            this, &MainWindow::onBoatChanged);

    // =========================================
    //  设置波浪参数按钮
    // =========================================
    waveConfigBtn_ = new QPushButton("🌊 设置", topBar);
    waveConfigBtn_->setFixedHeight(32);
    waveConfigBtn_->setStyleSheet(R"(
        QPushButton {
            background-color: white;
            color: black;
            font-size: 14px;
            border: 1px solid #888;
            border-radius: 4px;
            padding: 4px 12px;
        }
        QPushButton:hover {
            background-color: #0078d7;
            color: white;
        }
        QPushButton:disabled {
            background-color: #f0f0f0;
            color: #888;
        }
    )");

    connect(waveConfigBtn_, &QPushButton::clicked,
            this, &MainWindow::onOpenWaveConfig);

    topLayout->addWidget(boatLabel);
    topLayout->addWidget(boatSelector_);
    topLayout->addStretch();
    topLayout->addWidget(waveConfigBtn_);
    topBar->setLayout(topLayout);

    // 顶部栏背景设为白色
    topBar->setAutoFillBackground(true);
    topBar->setStyleSheet("background-color: white;");

    // ========== 仪表盘部分 ==========
    dashboard_ = new DashBoard(this);

    // ========== 主布局 ==========
    QWidget* central = new QWidget(this);
    auto* vLayout = new QVBoxLayout(central);
    vLayout->setContentsMargins(0, 0, 0, 0);
    vLayout->setSpacing(0);
    vLayout->addWidget(topBar);
    vLayout->addWidget(dashboard_, 1);
    central->setLayout(vLayout);

    // 整体背景设为黑色（仪表盘部分）
    central->setStyleSheet("background-color: black;");
    setCentralWidget(central);

    // ========== 状态栏 ==========
    statusBar()->setStyleSheet("background-color: #111; color: white;");
    statusBar()->showMessage("系统已启动，当前控制船只: boat1");

    currentBoat_ = "boat1";
}

/**
 * @brief 当用户切换船只时触发
 */
void MainWindow::onBoatChanged(const QString& name)
{
    currentBoat_ = name;  // 更新当前船只变量
    QString msg = tr("当前选择船只: %1").arg(name);
    statusBar()->showMessage(msg);
    qDebug() << "[INFO]" << msg;

    // TODO: 将当前选中船只发送给服务器
}

/**
 * @brief 打开波浪参数配置对话框
 */
void MainWindow::onOpenWaveConfig()
{
    WaveConfigDialog dlg(this);

    //  在打开对话框前，设置当前配置
    dlg.setConfig(currentWaveConfig_);

    //  接收新配置
    connect(&dlg, &WaveConfigDialog::configChanged,
            this, &MainWindow::onWaveConfigChanged);

    dlg.exec();  // 模态方式显示
}

/**
 * @brief 接收波浪参数变化信号
 */
void MainWindow::onWaveConfigChanged(const WaveConfig& cfg)
{
    QString msg = tr("风浪配置更新 → 幅值:%1m 周期:%2s 方向:%3rad 陡峭:%4 增益:%5")
                      .arg(cfg.amplitude)
                      .arg(cfg.period)
                      .arg(cfg.direction)
                      .arg(cfg.steepness)
                      .arg(cfg.gain);
    statusBar()->showMessage(msg);
    qDebug() << "[WAVE CONFIG]" << msg;

    currentWaveConfig_ = cfg;  // 保存当前配置
    // TODO: 后续这里可以把 cfg 与 currentBoat_ 一起发送给服务器
}

/* ============================================================
 * Dashboard 更新接口 —— 解耦 Dashboard 与外部模块
 * ============================================================*/

/**
 * @brief 更新风仪表
 */
void MainWindow::updateWind(double direction, double speed, double roll)
{
    if (dashboard_) dashboard_->setWind(direction, speed, roll);
}

/**
 * @brief 更新导航信息（经纬度、高度、航向、航速、俯仰）
 */
void MainWindow::updateNav(double lat, double lon, double alt,
                           double cog, double sog, double pitch)
{
    if (dashboard_) dashboard_->setNav(lat, lon, alt, cog, sog, pitch);
}

/**
 * @brief 更新引擎推力与舵角
 */
void MainWindow::updateEngines(double portOrder, double portRudder,
                               double stbdOrder, double stbdRudder)
{
    if (dashboard_) dashboard_->setEngines(portOrder, portRudder, stbdOrder, stbdRudder);
}

/**
 * @brief 更新推进系统（艏推、主速、艉推）
 */
void MainWindow::updatePropulsion(double bowThrust, double mainSpeed, double sternThrust)
{
    if (dashboard_) dashboard_->setPropulsion(bowThrust, mainSpeed, sternThrust);
}

/**
 * @brief 更新加速度与舵角显示（三角标记）
 */
void MainWindow::updateSpeedAndRudder(double accel, double mainSpeed,
                                      double rudder_port, double rudder_stbd)
{
    if (dashboard_) dashboard_->setSpeedAndRudder(accel, mainSpeed, rudder_port, rudder_stbd);
}

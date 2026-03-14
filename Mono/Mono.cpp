#include "Mono.h"
#include "TicController.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QSpacerItem>
#include <QIntValidator>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

Mono::Mono(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    // Create runtime controls
    QWidget *central = ui.centralWidget;
    auto *vbox = new QVBoxLayout(central);

    auto *connGroup = new QGroupBox(tr("Connection"), central);
    auto *connLayout = new QHBoxLayout(connGroup);
    m_portEdit = new QLineEdit(connGroup);
    m_portEdit->setPlaceholderText("COM3");
    m_connectBtn = new QPushButton(tr("Connect"), connGroup);
    connLayout->addWidget(m_portEdit);
    connLayout->addWidget(m_connectBtn);
    vbox->addWidget(connGroup);

    auto *ctrlGroup = new QGroupBox(tr("Control"), central);
    auto *ctrlLayout = new QHBoxLayout(ctrlGroup);
    m_homeBtn = new QPushButton(tr("Home"), ctrlGroup);
    m_posEdit = new QLineEdit(ctrlGroup);
    m_posEdit->setValidator(new QIntValidator(-1000000, 1000000, m_posEdit));
    m_posEdit->setPlaceholderText("position steps");
    m_moveBtn = new QPushButton(tr("Move"), ctrlGroup);
    ctrlLayout->addWidget(m_homeBtn);
    ctrlLayout->addWidget(m_posEdit);
    ctrlLayout->addWidget(m_moveBtn);
    vbox->addWidget(ctrlGroup);

    m_statusLabel = new QLabel(tr("Disconnected"), central);
    vbox->addWidget(m_statusLabel);
    vbox->addStretch();

    // Controller
    m_tic = new TicController(this);
    m_tic->setTicT825Mode(true); // default to T825 behavior

    // Connect signals
    connect(m_connectBtn, &QPushButton::clicked, this, &Mono::onConnectClicked);
    connect(m_homeBtn, &QPushButton::clicked, this, &Mono::onHomeClicked);
    connect(m_moveBtn, &QPushButton::clicked, this, &Mono::onMoveClicked);

    // Use callbacks from TicController (avoids requiring moc for new class)
    m_tic->setPositionCallback([this](qint64 pos){
        // Ensure executed on GUI thread
        QMetaObject::invokeMethod(this, "onPositionChanged", Qt::QueuedConnection, Q_ARG(qint64, pos));
    });
    m_tic->setConnectedCallback([this](bool c){
        QMetaObject::invokeMethod(this, "onConnectedChanged", Qt::QueuedConnection, Q_ARG(bool, c));
    });
    m_tic->setErrorCallback([this](const QString &msg){
        QMetaObject::invokeMethod(m_statusLabel, "setText", Qt::QueuedConnection, Q_ARG(QString, msg));
    });
}

Mono::~Mono()
{}

void Mono::onConnectClicked()
{
    const QString port = m_portEdit->text().trimmed();
    bool ok = false;
    if (!port.isEmpty()) {
        ok = m_tic->openPort(port);
    }
    if (!ok) {
        // Simulation mode
        m_statusLabel->setText(tr("Simulation mode (no serial)"));
        m_connectBtn->setText(tr("Simulating"));
        m_connectBtn->setEnabled(false);
    }
}

void Mono::onHomeClicked()
{
    if (m_tic) m_tic->home();
}

void Mono::onMoveClicked()
{
    if (!m_tic) return;
    bool ok = false;
    qint64 pos = m_posEdit->text().toLongLong(&ok);
    if (!ok) return;
    m_tic->moveTo(pos);
}

void Mono::onPositionChanged(qint64 pos)
{
    m_statusLabel->setText(tr("Position: %1").arg(pos));
}

void Mono::onConnectedChanged(bool connected)
{
    if (connected) {
        m_statusLabel->setText(tr("Connected"));
        m_connectBtn->setText(tr("Connected"));
        m_connectBtn->setEnabled(false);
    } else {
        // keep showing simulation state if in simulation
    }
}


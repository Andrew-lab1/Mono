#include "TicController.h"
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTimer>
#include <QByteArray>

TicController::TicController(QObject *parent)
    : QObject(parent)
{
    m_simTimer = new QTimer(this);
    m_simTimer->setInterval(50);
    connect(m_simTimer, &QTimer::timeout, this, &TicController::onSimulateStep);
}

TicController::~TicController()
{
    close();
}

bool TicController::openPort(const QString &portName, int baud)
{
    close();
    // Try to open serial port
    m_serial = new QSerialPort(portName, this);
    m_serial->setBaudRate(baud);
    if (!m_serial->open(QIODevice::ReadWrite)) {
        // fallback to simulation
        delete m_serial;
        m_serial = nullptr;
        m_simulation = true;
        if (m_connectedCb) m_connectedCb(false);
        return false;
    }

    m_simulation = false;
    connect(m_serial, &QSerialPort::readyRead, this, &TicController::onReadyRead);
    if (m_connectedCb) m_connectedCb(true);
    return true;
}

void TicController::close()
{
    if (m_serial) {
        m_serial->close();
        m_serial->deleteLater();
        m_serial = nullptr;
    }
    if (m_simTimer) m_simTimer->stop();
    m_simulation = true;
    if (m_connectedCb) m_connectedCb(false);
}

bool TicController::isConnected() const
{
    return m_serial != nullptr;
}

void TicController::home()
{
    // For a real Tic controller we'd send the appropriate command here.
    // For simulation, just move to zero.
    moveTo(0);
}

void TicController::moveTo(qint64 position)
{
    if (!m_simulation && m_serial) {
        // TODO: implement real Tic protocol serialization here.
        // For now report error to callback.
        if (m_ticT825Mode) {
            if (m_errorCb) m_errorCb("Serial control for Tic T825 not implemented in this stub");
        } else {
            if (m_errorCb) m_errorCb("Serial control not implemented in this stub");
        }
        return;
    }

    // Simulate movement
    m_targetPosition = position;
    if (m_position == m_targetPosition) {
        if (m_positionCb) m_positionCb(m_position);
        return;
    }
    m_simTimer->start();
}

void TicController::onReadyRead()
{
    // Parse incoming data from Tic - not implemented in this minimal stub
    QByteArray data = m_serial->readAll();
    Q_UNUSED(data);
}

void TicController::onSimulateStep()
{
    const qint64 step = m_ticT825Mode ? 100 : 10;
    if (m_position < m_targetPosition) {
        m_position += step;
        if (m_position >= m_targetPosition) m_position = m_targetPosition;
        if (m_positionCb) m_positionCb(m_position);
    } else if (m_position > m_targetPosition) {
        m_position -= step;
        if (m_position <= m_targetPosition) m_position = m_targetPosition;
        if (m_positionCb) m_positionCb(m_position);
    }

    if (m_position == m_targetPosition) {
        m_simTimer->stop();
    }
}

#pragma once

#include <QObject>
#include <functional>

class QSerialPort;
class QTimer;

class TicController : public QObject
{
public:
    explicit TicController(QObject *parent = nullptr);
    ~TicController();

    // Try to open a serial port. If it fails, controller falls back to simulation mode.
    bool openPort(const QString &portName, int baud = 115200);
    void close();
    bool isConnected() const;

    // Commands
    void home();
    void moveTo(qint64 position);
    qint64 position() const { return m_position; }

    // Configure device model-specific behavior (Tic T825 support)
    void setTicT825Mode(bool enable) { m_ticT825Mode = enable; }

    // Callback setters (used instead of Qt signals to avoid requiring moc)
    void setConnectedCallback(std::function<void(bool)> cb) { m_connectedCb = std::move(cb); }
    void setPositionCallback(std::function<void(qint64)> cb) { m_positionCb = std::move(cb); }
    void setErrorCallback(std::function<void(const QString&)> cb) { m_errorCb = std::move(cb); }

private slots:
    void onReadyRead();
    void onSimulateStep();

private:
    QSerialPort *m_serial = nullptr;
    bool m_simulation = true;
    qint64 m_position = 0;
    qint64 m_targetPosition = 0;
    QTimer *m_simTimer = nullptr;

    std::function<void(bool)> m_connectedCb;
    std::function<void(qint64)> m_positionCb;
    std::function<void(const QString&)> m_errorCb;
    bool m_ticT825Mode = false;
};

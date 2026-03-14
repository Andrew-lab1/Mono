#pragma once

#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QLabel>
#include "ui_Mono.h"

class TicController;

class Mono : public QMainWindow
{
    Q_OBJECT

public:
    Mono(QWidget *parent = nullptr);
    ~Mono();

private slots:
    void onConnectClicked();
    void onHomeClicked();
    void onMoveClicked();
    void onPositionChanged(qint64 pos);
    void onConnectedChanged(bool connected);

private:
    Ui::MonoClass ui;

    // Simple controls created at runtime
    QLineEdit *m_portEdit = nullptr;
    QPushButton *m_connectBtn = nullptr;
    QPushButton *m_homeBtn = nullptr;
    QLineEdit *m_posEdit = nullptr;
    QPushButton *m_moveBtn = nullptr;
    QLabel *m_statusLabel = nullptr;

    TicController *m_tic = nullptr;
};


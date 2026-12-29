#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVector>

#include "core/graph.h"
#include "core/securitytrace.h"

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    Graph network;
    SecurityTrace trace;
    QVector<QPushButton *> nodeButtons;
    QLabel *statusLabel = nullptr;
    QLabel *traceLabel = nullptr;
    bool gameOver = false;
    bool missionCompleted = false;
    int capturesSincePulse = 0;
    int tracePulses = 0;
    QString statusText = "Entry point secured. Expand through connected nodes.";

    void buildMission();
    void refreshBoard();
    void selectNode(int id);
    void advanceTrace();
};

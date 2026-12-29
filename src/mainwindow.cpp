#include "mainwindow.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("CYBERTRACE | Network Infiltration");
    resize(1120, 760);
    buildMission();

    auto *central = new QWidget(this);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(34, 28, 34, 28);
    root->setSpacing(18);

    auto *header = new QHBoxLayout;
    auto *title = new QLabel("CYBERTRACE", central);
    title->setStyleSheet("color:#E6B85C;font-size:28px;font-weight:800;letter-spacing:4px;");
    auto *subtitle = new QLabel("NETWORK INFILTRATION  /  MISSION 01", central);
    subtitle->setStyleSheet("color:#888B86;font-size:11px;letter-spacing:2px;");
    header->addWidget(title);
    header->addStretch();
    header->addWidget(subtitle);
    root->addLayout(header);

    auto *separator = new QFrame(central);
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet("color:#343832;");
    root->addWidget(separator);

    auto *intro = new QLabel("FIRST BREACH", central);
    intro->setStyleSheet("color:#F0EEE8;font-size:20px;font-weight:700;");
    auto *instructions = new QLabel(
        "Capture connected network nodes and reach the Registry before the security trace catches you. "
        "Select an adjacent node to attempt a capture. Higher-rated nodes are harder to breach.",
        central);
    instructions->setWordWrap(true);
    instructions->setStyleSheet("color:#A6A79F;font-size:13px;");

    root->addWidget(intro);
    root->addWidget(instructions);

    auto *content = new QHBoxLayout;
    content->setSpacing(22);

    auto *boardPanel = new QFrame(central);
    boardPanel->setStyleSheet("QFrame{background:#20231F;border:1px solid #3A3D35;border-radius:10px;}");
    auto *board = new QGridLayout(boardPanel);
    board->setContentsMargins(24, 24, 24, 24);
    board->setSpacing(14);

    const int positions[6][2] = {
        {0, 0}, {0, 1}, {1, 0}, {1, 1}, {2, 1}, {2, 0}
    };

    for (int id = 0; id < network.nodeCount(); ++id)
    {
        auto *button = new QPushButton(boardPanel);
        button->setMinimumSize(170, 92);
        button->setCursor(Qt::PointingHandCursor);
        nodeButtons.push_back(button);
        board->addWidget(button, positions[id][0], positions[id][1]);
        connect(button, &QPushButton::clicked, this, [this, id] { selectNode(id); });
    }

    content->addWidget(boardPanel, 3);

    auto *sidePanel = new QFrame(central);
    sidePanel->setMinimumWidth(235);
    sidePanel->setStyleSheet("QFrame{background:#20231F;border:1px solid #3A3D35;border-radius:10px;}");
    auto *side = new QVBoxLayout(sidePanel);
    side->setContentsMargins(18, 18, 18, 18);
    side->setSpacing(12);

    auto *systemTitle = new QLabel("MISSION STATUS", sidePanel);
    systemTitle->setStyleSheet("color:#E6B85C;font-size:12px;font-weight:700;letter-spacing:2px;");
    statusLabel = new QLabel(sidePanel);
    statusLabel->setWordWrap(true);
    statusLabel->setStyleSheet("color:#D6D4CC;font-size:13px;");
    traceLabel = new QLabel(sidePanel);
    traceLabel->setWordWrap(true);
    traceLabel->setStyleSheet("color:#E07866;font-size:13px;");
    auto *legend = new QLabel(
        "NODE KEY\n\nAMBER  Neutral node\nBLUE  Captured node\nRED  Security trace\nGREEN  Mission target",
        sidePanel);
    legend->setStyleSheet("color:#A6A79F;font-size:12px;line-height:1.5;");
    side->addWidget(systemTitle);
    side->addWidget(statusLabel);
    side->addWidget(traceLabel);
    side->addSpacing(12);
    side->addWidget(legend);
    side->addStretch();

    content->addWidget(sidePanel, 1);
    root->addLayout(content, 1);

    auto *footer = new QLabel("OBJECTIVE: ACCESS THE REGISTRY  •  AVOID THE SECURITY TRACE", central);
    footer->setAlignment(Qt::AlignCenter);
    footer->setStyleSheet("color:#777B72;font-size:10px;letter-spacing:2px;");
    root->addWidget(footer);

    central->setStyleSheet("background:#171A17;");
    setCentralWidget(central);
    refreshBoard();
}

void MainWindow::buildMission()
{
    const int entry = network.addNode("ENTRY GATE", NodeType::Entry, 1);
    const int relay = network.addNode("RELAY NODE", NodeType::Standard, 1);
    const int data = network.addNode("DATA STORE", NodeType::DataStore, 1);
    const int firewall = network.addNode("FIREWALL", NodeType::Firewall, 2);
    const int registry = network.addNode("REGISTRY", NodeType::Registry, 2);
    const int security = network.addNode("SECURITY", NodeType::Security, 3);

    network.addEdge(entry, relay);
    network.addEdge(entry, data);
    network.addEdge(relay, firewall);
    network.addEdge(data, firewall);
    network.addEdge(firewall, registry);
    network.addEdge(security, relay);
    network.addEdge(security, firewall);

    network.node(entry)->captured = true;
    trace.start(network, security);
}

void MainWindow::refreshBoard()
{
    for (int id = 0; id < network.nodeCount(); ++id)
    {
        const NetworkNode *node = network.node(id);
        QString state = node->captured ? "CAPTURED" : "NEUTRAL";
        QString color = node->captured ? "#72A8E6" : "#D5A84F";

        if (node->type == NodeType::Registry)
            color = node->captured ? "#72A8E6" : "#78B987";
        if (node->type == NodeType::Security)
            color = "#D86D60";

        nodeButtons[id]->setText(QString::fromStdString(node->name) +
                                 "\n" + state +
                                 "\nRATING " + QString::number(node->rating));
        nodeButtons[id]->setStyleSheet(
            "QPushButton{background:#292D28;color:" + color +
            ";border:1px solid " + color +
            ";border-radius:8px;font-size:12px;font-weight:700;padding:8px;}"
            "QPushButton:hover{background:#343A32;}"
            "QPushButton:disabled{color:#777B72;background:#222620;border-color:#3A3D35;}");
        nodeButtons[id]->setEnabled(!gameOver && !node->captured && node->type != NodeType::Security);
    }

    statusLabel->setText(statusText);
    traceLabel->setText("Security trace pulses: " + QString::number(tracePulses) +
                        "\\nBFS expands one network layer per pulse.");
}

void MainWindow::selectNode(int id)
{
    if (gameOver)
        return;

    NetworkNode *target = network.node(id);
    if (!target)
        return;

    bool reachable = false;
    for (int neighbour : network.neighbours(id))
    {
        if (network.node(neighbour)->captured)
        {
            reachable = true;
            break;
        }
    }

    if (!reachable)
    {
        statusLabel->setText("ACCESS DENIED: capture a neighbouring node first.");
        return;
    }

    target->captured = true;
    statusText = "Captured " + QString::fromStdString(target->name) + ".";

    if (target->type == NodeType::Registry)
    {
        gameOver = true;
        missionCompleted = true;
        statusText = "MISSION COMPLETE: Registry accessed.";
        refreshBoard();
        return;
    }

    ++capturesSincePulse;
    if (capturesSincePulse >= 2)
    {
        capturesSincePulse = 0;
        advanceTrace();
    }
    refreshBoard();
}

void MainWindow::advanceTrace()
{
    ++tracePulses;
    const auto reached = trace.advance(network);

    for (int id : reached)
    {
        const NetworkNode *node = network.node(id);
        if (node && node->captured)
        {
            gameOver = true;
            missionCompleted = false;
            statusText = "SECURITY BREACH DETECTED: trace reached " +
                         QString::fromStdString(node->name) + ".";
            return;
        }
    }
}

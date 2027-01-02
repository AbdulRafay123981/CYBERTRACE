#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVector>

#include "core/account_bst.h"
#include "core/account_avl.h"
#include "core/graph.h"
#include "core/securitytrace.h"

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    Graph network;
    SecurityTrace trace;
    AccountBST accounts;
    AccountAVL balancedAccounts;
    QVector<QPushButton *> nodeButtons;
    QLabel *statusLabel = nullptr;
    QLabel *traceLabel = nullptr;
    QLabel *accountLabel = nullptr;
    QPushButton *auditButton = nullptr;
    QPushButton *revokeButton = nullptr;
    QPushButton *verifyAvlButton = nullptr;
    int dataStoreNodeId = -1;
    int firewallNodeId = -1;
    int compromisedAccountId = -1;
    bool accountLocated = false;
    bool avlVerified = false;
    bool accountRevoked = false;
    bool gameOver = false;
    int capturesSincePulse = 0;
    int tracePulses = 0;
    QString statusText = "Entry point secured. Expand through connected nodes.";

    void buildMission();
    void refreshBoard();
    void selectNode(int id);
    void advanceTrace();
    void auditAccounts();
    void verifyWithAvl();
    void revokeCompromisedAccount();
};

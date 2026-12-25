#include "mainwindow.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("CYBERTRACE");
    resize(1100, 720);

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    auto *title = new QLabel("CYBERTRACE", central);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "color: #C69A4B;"
        "font-size: 32px;"
        "font-weight: 700;"
        "letter-spacing: 5px;"
    );

    auto *subtitle = new QLabel("NETWORK INFILTRATION SIMULATION", central);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(
        "color: #A7A297;"
        "font-size: 12px;"
        "letter-spacing: 2px;"
    );

    central->setStyleSheet("background-color: #171714;");

    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addStretch();

    setCentralWidget(central);
}

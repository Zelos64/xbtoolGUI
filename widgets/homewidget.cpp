#include "homewidget.h"

HomeWidget::HomeWidget(QStackedWidget *stackWidget, QWidget *parent)
    : QWidget(parent), stack(stackWidget)
{
    // QWidget *home = new QWidget();
    QGridLayout *gridLayout = new QGridLayout(this);
    QLabel *choiceGame = new QLabel("Choose game :", this);

    buttonXB1   = new QPushButton("Xenoblade 1", this);
    buttonXB1DE = new QPushButton("Xenoblade 1 DE", this);
    buttonXB2   = new QPushButton("Xenoblade 2", this);
    buttonXB3   = new QPushButton("Xenoblade 3", this);
    buttonXBX   = new QPushButton("Xenoblade X", this);
    buttonXBXDE = new QPushButton("Xenoblade X DE", this);

    // connect(buttonXB1,   &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xb1");});
    // connect(buttonXB1DE, &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xb1de");});
    // connect(buttonXB2,   &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xb2");});
    // connect(buttonXB3,   &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xb3");});
    // connect(buttonXBX,   &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xbx");});
    // connect(buttonXBXDE, &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xbxde");});

    buttonXB1   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXB1DE ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXB2   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXB3   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXBX   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXBXDE ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    gridLayout->addWidget(choiceGame, 0, 0, 1, 2);
    gridLayout->addWidget(buttonXB1,        1, 0);
    gridLayout->addWidget(buttonXB1DE,      1, 1);
    gridLayout->addWidget(buttonXB2,        2, 0);
    gridLayout->addWidget(buttonXB3,        2, 1);
    gridLayout->addWidget(buttonXBX,        3, 0);
    gridLayout->addWidget(buttonXBXDE,      3, 1);
}
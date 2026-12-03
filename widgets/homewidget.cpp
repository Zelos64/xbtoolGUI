#include "homewidget.h"

HomeWidget::HomeWidget(AppState *state, QStackedWidget *stackWidget, QWidget *parent)
    : QWidget(parent), m_state(state), stack(stackWidget)
{
    QGridLayout *gridLayout = new QGridLayout(this);
    QLabel *choiceGame = new QLabel("Choose game :", this);

    buttonXB1   = new QPushButton("Xenoblade 1", this);
    buttonXB1DE = new QPushButton("Xenoblade 1 DE", this);
    buttonXB2   = new QPushButton("Xenoblade 2", this);
    buttonXB3   = new QPushButton("Xenoblade 3", this);
    buttonXBX   = new QPushButton("Xenoblade X", this);
    buttonXBXDE = new QPushButton("Xenoblade X DE", this);

    connect(buttonXB1,   &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xb1";
        stack->setCurrentIndex(1);
    });
    connect(buttonXB1DE, &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xb1de";
        stack->setCurrentIndex(1);
    });
    connect(buttonXB2,   &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xb2";
        stack->setCurrentIndex(1);
    });
    connect(buttonXB3,   &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xb3";
        stack->setCurrentIndex(1);
    });
    connect(buttonXBX,   &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xbx";
        stack->setCurrentIndex(1);
    });
    connect(buttonXBXDE, &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xbxde";
        stack->setCurrentIndex(1);
    });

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

// void HomeWidget::onHomeButtonClicked(QString commandGame)
// {
//     // CSGedit->setText("Current selected game : " + commandGame);
//     // stack->setCurrentIndex(1);
// }
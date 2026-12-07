#include "homewidget.h"

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>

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
        m_state->fullGameName = buttonXB1->text();
        stack->setCurrentIndex(1);
    });
    connect(buttonXB1DE, &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xb1de";
        m_state->fullGameName = buttonXB1DE->text();
        stack->setCurrentIndex(1);
    });
    connect(buttonXB2,   &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xb2";
        m_state->fullGameName = buttonXB2->text();
        m_state->archiveName = "bf2";
        stack->setCurrentIndex(1);
    });
    connect(buttonXB3,   &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xb3";
        m_state->fullGameName = buttonXB3->text();
        m_state->archiveName = "bf3";
        stack->setCurrentIndex(1);
    });
    connect(buttonXBX,   &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xbx";
        m_state->fullGameName = buttonXBX->text();
        stack->setCurrentIndex(1);
    });
    connect(buttonXBXDE, &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "xbxde";
        m_state->fullGameName = buttonXBXDE->text();
        m_state->archiveName = "sts";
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
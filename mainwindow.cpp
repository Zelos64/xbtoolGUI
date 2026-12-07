#include "mainwindow.h"
#include "widgets/homewidget.h"
#include "widgets/taskwidget.h"

#include <QGuiApplication>
#include <QRect>
#include <QScreen>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    centralWidget(new QWidget(this))
{
    stack = new QStackedWidget(centralWidget);
    HomeWidget *homewidget = new HomeWidget(&m_state, stack, this);
    TaskWidget *taskwidget = new TaskWidget(&m_state, stack, this);
    stack->addWidget(homewidget);
    stack->addWidget(taskwidget);
    stack->setCurrentIndex(0);
    setCentralWidget(stack);
    // resize(sizeHint()); replace the line below with this one when the layout task will be correctly defined
    setFixedSize(sizeHint());
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenRect = screen->availableGeometry();
    this->move(screenRect.center() - this->rect().center());
}

MainWindow::~MainWindow(){}

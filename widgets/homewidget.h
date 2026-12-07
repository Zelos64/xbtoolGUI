#ifndef HOMEWIDGET_H
#define HOMEWIDGET_H

#include <QWidget>

#include "appstate.h"

class QPushButton;
class QStackedWidget;

class HomeWidget : public QWidget
{
    Q_OBJECT

public:
    HomeWidget(AppState *state, QStackedWidget *stackWidget, QWidget *parent = nullptr);

private:
    AppState *m_state;
    QStackedWidget *stack;
    QPushButton *buttonXB1;
    QPushButton *buttonXB1DE;
    QPushButton *buttonXB2;
    QPushButton *buttonXB3;
    QPushButton *buttonXBX;
    QPushButton *buttonXBXDE;
};

#endif

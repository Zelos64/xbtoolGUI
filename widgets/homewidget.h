#ifndef HOMEWIDGET_H
#define HOMEWIDGET_H

#include <QWidget>
#include <QMainWindow>
#include <QApplication>
#include <Qt>
#include <QStackedLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include <QLineEdit>
#include <QFileDialog>
#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>
#include <QDebug>
#include <QProcess>
#include <QProgressBar>
#include <QPlainTextEdit>
#include <QRegularExpression>
#include <QScrollBar>
#include <QScreen>
#include <QStackedWidget>
#include "appstate.h"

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

private slots:
    // void onHomeButtonClicked(QString);
};

#endif // HOMEWIDGET_H

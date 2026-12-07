#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "appstate.h"

class QStackedWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QWidget* getCentralWidget() const {return centralWidget;}

private:
    AppState m_state;
    QWidget *centralWidget;
    QStackedWidget *stack;
    // void ExtractArchiveDialog();
    void ReplaceArchiveDialog();
    void DecryptBdatDialog();
};
#endif

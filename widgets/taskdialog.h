#ifndef TASKDIALOG_H
#define TASKDIALOG_H

#include <QDialog>
#include <QString>

struct AppState;
class OptionWidget;
class QGridLayout;

class TaskDialog : public QDialog
{
    Q_OBJECT

public:
    TaskDialog(AppState *state, QWidget *parent = nullptr);
    void addOption(OptionWidget *option);

private:
    AppState *m_state;
};

#endif // TASKDIALOG_H

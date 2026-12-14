#ifndef PROCESSDIALOG_H
#define PROCESSDIALOG_H

#include <QWidget>
#include <QDialog>
#include <QString>

struct AppState;
class QProcess;
class QProgressBar;
class QPushButton;

class ProcessDialog : public QDialog
{
    Q_OBJECT

public:
    ProcessDialog(AppState *state, QWidget *parent = nullptr);

private:
    AppState *m_state;
    QProcess *m_process;
    QProgressBar *m_bar;
    QPushButton *m_buttonClose;
    QPushButton *m_buttonCancel;
    QString m_buffer;
};

#endif // PROCESSDIALOG_H

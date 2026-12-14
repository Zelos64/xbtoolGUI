#include "taskdialog.h"
#include "optionwidget.h"
#include "processdialog.h"
#include "../appstate.h"

#include <QDebug>
#include <QFileInfo>
#include <QLayout>
#include <QMessageBox>
#include <QPushButton>

TaskDialog::TaskDialog(AppState *state, QWidget *parent)
    : QDialog(parent), m_state(state)
{
    m_state->clearOptions();

    setWindowTitle(m_state->commandTask);

    QPushButton *buttonOk = new QPushButton("OK", this);
    QPushButton *buttonCancel = new QPushButton("Cancel", this);
    buttonOk->setMinimumWidth(100);
    buttonCancel->setMinimumWidth(100);

    QHBoxLayout *rowValidation = new QHBoxLayout(this);
    rowValidation->addWidget(buttonOk);
    rowValidation->addWidget(buttonCancel);


}
#include "processdialog.h"
#include "../appstate.h"

#include <QLayout>
#include <QProcess>
#include <QProgressBar>
#include <QPushButton>
#include <QRegularExpression>

ProcessDialog::ProcessDialog(AppState *state, QWidget *parent)
    : QDialog(parent), m_state(state)
{
    setWindowTitle("XbTool - " + m_state->commandTask);
    setMinimumSize(500, 100);

    QVBoxLayout *layout = new QVBoxLayout(this);

    m_bar = new QProgressBar(this);
    m_bar->setRange(0, 100);
    m_bar->setValue(0);
    layout->addWidget(m_bar);

    m_process = new QProcess(this);

    // Vibecoded part to get % value from xbtool output
    connect(m_process, &QProcess::readyReadStandardOutput, this, [this]()
    {
        m_buffer += QString::fromLocal8Bit(m_process->readAllStandardOutput());
        static const QRegularExpression re("/.*?(\\d{1,3}(?:[.,]\\d+)?)\\s*%");
        QRegularExpressionMatchIterator it = re.globalMatch(m_buffer);
        double lastValue = -1.0;
        while (it.hasNext())
        {
            QRegularExpressionMatch m = it.next();
            QString num = m.captured(1);
            num.replace(',', '.');
            lastValue = num.toDouble();
        }
        if (lastValue >= 0.0 && lastValue <= 100.0)
        {
            m_bar->setValue(qRound(lastValue));
            m_bar->setFormat(QString::number(lastValue, 'f', 1) + " %");
        }
    });

    m_buttonClose = new QPushButton("Close", this);
    m_buttonClose->setEnabled(false);
    layout->addWidget(m_buttonClose);
    connect(m_buttonClose, &QPushButton::clicked, this, &QDialog::accept);

    m_buttonCancel = new QPushButton("Cancel", this);
    layout->addWidget(m_buttonCancel);
    connect(m_buttonCancel, &QPushButton::clicked, this, [this]()
    {
        if (m_process->state() == QProcess::Running) {m_process->kill();}
        m_buttonCancel->setEnabled(false);
        m_buttonClose->setEnabled(true);
    });

    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, [this](int, QProcess::ExitStatus)
    {
        m_bar->setValue(100);
        m_bar->setFormat("100 %");
        m_buttonCancel->setEnabled(false);
        m_buttonClose->setEnabled(true);
    });

    m_process->start(m_state->programExePath, m_state->commandUser);
}

#ifndef TASKWIDGET_H
#define TASKWIDGET_H

#include <QMainWindow>
#include <QApplication>
#include <QWidget>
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

class QShowEvent;
class TaskWidget : public QWidget
{
    Q_OBJECT

protected:
    void showEvent(QShowEvent *event) override;

public:
    TaskWidget(AppState *state, QStackedWidget *stackWidget, QWidget *parent = nullptr);

    QFont bold;
    QFont italic;
    QFont bolditalic;

private:
    AppState *m_state;
    QStackedWidget *stack;
    QLabel *CSGedit;
    void applyGameState();
    // void ExtractArchiveDialog();
    // void ReplaceArchiveDialog();
    // void DecryptBdatDialog();
    QPushButton *buttonXB1;
    QPushButton *buttonXB1DE;
    QPushButton *buttonXB2;
    QPushButton *buttonXB3;
    QPushButton *buttonXBX;
    QPushButton *buttonXBXDE;
    QPushButton *buttonExtractArchive;
    QPushButton *buttonReplaceArchive;
    QPushButton *buttonDecryptBdat;
    QPushButton *buttonBdatCodeGen;
    QPushButton *buttonBdat2Html;
    QPushButton *buttonBdat2Json;
    QPushButton *buttonBdat2Psql;
    QPushButton *buttonGenerateData;
    QPushButton *buttonDescrambleScript;
    QPushButton *buttonExtractWilay;
    QPushButton *buttonCreateBlade;
    QPushButton *buttonReadSave;
    QPushButton *buttonDecompressIraSave;
    QPushButton *buttonGenerateDropTables;
};

#endif

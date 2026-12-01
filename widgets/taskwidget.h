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

class TaskWidget : public QWidget
{
    Q_OBJECT

public:
    TaskWidget(QStackedWidget *stackWidget, QWidget *parent = nullptr);

    QStringList commandUser;
    QString commandGame;
    QString commandTask;
    QString archiveName;
    QString commandBDAT;
    QString commandInput;
    // This path work only because it's a debug build
    QString programOGpath = QDir("../../../../Xenoforge-dependencies/XbTool").absoluteFilePath("XbTool.exe");

    QString currentExplorerFolder;

    QFont bold;
    QFont italic;
    QFont bolditalic;

private:
    QStackedWidget *stack;
    QLabel *CSGedit;
    // void ExtractArchiveDialog();
    void ReplaceArchiveDialog();
    void DecryptBdatDialog();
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

#endif // TASKWIDGET_H

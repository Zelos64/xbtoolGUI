#include "taskwidget.h"

// TaskWidget::TaskWidget()
TaskWidget::TaskWidget(QStackedWidget *stackWidget, QWidget *parent)
    : QWidget(parent), stack(stackWidget)
{
    bold.setBold(true);
    italic.setItalic(true);
    bolditalic.setBold(true);
    bolditalic.setItalic(true);

    // QWidget *task = new QWidget();
    QGridLayout *taskGridLayout = new QGridLayout(this);
    // CSG mean Current Selected Game
    CSGedit = new QLabel("Current selected game : ...", this);
    taskGridLayout->addWidget(CSGedit, 0, 0);

    QPushButton *backToGameList = new QPushButton("Back");
    backToGameList->setMaximumWidth(60);
    connect(backToGameList, &QPushButton::clicked, this, [this]()
    {
        commandGame = "";
        archiveName = "";
        stack->setCurrentIndex(0);
    });
    taskGridLayout->addWidget(backToGameList, 0, 1, 2, 1);

    QLabel *choiceTask = new QLabel("Choose task :", this);
    choiceTask->setFont(bold);
    taskGridLayout->addWidget(choiceTask, 1, 0);

    QLabel *archive = new QLabel("Archive", this);
    buttonExtractArchive = new QPushButton("Extract Archive", this);
    connect(buttonExtractArchive, &QPushButton::clicked, this, [this]()
            {
                commandTask = "ExtractArchive";
                // ExtractArchiveDialog();
            });

    buttonReplaceArchive = new QPushButton("Replace Archive", this);
    connect(buttonReplaceArchive, &QPushButton::clicked, this, [this]()
            {
                //QMessageBox::information(this, "WIP", "This task isn't implemented yet.");
                commandTask = "ReplaceArchive";
                // ReplaceArchiveDialog();
            });

    buttonExtractArchive->setMinimumWidth(200);
    buttonReplaceArchive->setMinimumWidth(200);

    taskGridLayout->addWidget(archive, 2, 0);
    taskGridLayout->addWidget(buttonExtractArchive, 3, 0);
    taskGridLayout->addWidget(buttonReplaceArchive, 4, 0);

    QLabel *bdat = new QLabel("BDAT", this);
    buttonDecryptBdat = new QPushButton("Decrypt Bdat", this);
    connect(buttonDecryptBdat, &QPushButton::clicked, this, [this]()
            {
                commandTask = "DecryptBdat";
                // DecryptBdatDialog();
            });

    buttonBdatCodeGen = new QPushButton("Bdat code generator", this);

    buttonBdat2Html = new QPushButton("Bdat to HTML", this);

    buttonBdat2Json = new QPushButton("Bdat to JSON", this);

    buttonBdat2Psql = new QPushButton("Bdat to PSQL", this);

    buttonGenerateData = new QPushButton("Generate Data", this);

    taskGridLayout ->addWidget(bdat,         2, 1);
    taskGridLayout ->addWidget(buttonDecryptBdat,  3, 1);
    taskGridLayout ->addWidget(buttonBdatCodeGen,  4, 1);
    taskGridLayout ->addWidget(buttonBdat2Html,    5, 1);
    taskGridLayout ->addWidget(buttonBdat2Json,    6, 1);
    taskGridLayout ->addWidget(buttonBdat2Psql,    7, 1);
    taskGridLayout ->addWidget(buttonGenerateData, 8, 1);

    buttonDecryptBdat    ->setMinimumWidth(200);
    buttonBdatCodeGen    ->setMinimumWidth(200);
    buttonBdat2Html      ->setMinimumWidth(200);
    buttonBdat2Json      ->setMinimumWidth(200);
    buttonBdat2Psql      ->setMinimumWidth(200);
    buttonGenerateData   ->setMinimumWidth(200);

    QLabel *other = new QLabel("Other", this);
    buttonDescrambleScript = new QPushButton("Descramble Script", this);
    buttonExtractWilay = new QPushButton("Extract Wilay", this);

    buttonDescrambleScript->setMinimumWidth(200);
    buttonExtractWilay->setMinimumWidth(200);

    taskGridLayout->addWidget(other, 2, 2);
    taskGridLayout->addWidget(buttonDescrambleScript, 3, 2);
    taskGridLayout->addWidget(buttonExtractWilay, 4, 2);

    QLabel *xb2only = new QLabel("Xenoblade 2 only", this);
    buttonCreateBlade= new QPushButton("Create Blade", this);
    buttonCreateBlade->setEnabled(false);

    buttonReadSave = new QPushButton("Read Save", this);
    buttonReadSave->setEnabled(false);

    buttonDecompressIraSave  = new QPushButton("Decompress Ira Save", this);
    buttonDecompressIraSave->setEnabled(false);

    taskGridLayout->addWidget(xb2only, 2, 3);
    taskGridLayout->addWidget(buttonCreateBlade, 3, 3);
    taskGridLayout->addWidget(buttonReadSave, 4, 3);
    taskGridLayout->addWidget(buttonDecompressIraSave, 5, 3);

    buttonCreateBlade->setMinimumWidth(200);
    buttonReadSave->setMinimumWidth(200);
    buttonDecompressIraSave->setMinimumWidth(200);

    QLabel *xb1DEonly = new QLabel("Xenoblade DE only", this);
    buttonGenerateDropTables = new QPushButton("Generate Drop Tables", this);
    buttonGenerateDropTables->setEnabled(false);

    buttonGenerateDropTables->setMinimumWidth(200);

    taskGridLayout->addWidget(xb1DEonly, 2, 4);
    taskGridLayout->addWidget(buttonGenerateDropTables, 3, 4);

    archive->setFont(italic);
    bdat->setFont(italic);
    other->setFont(italic);
    xb2only->setFont(italic);
    xb1DEonly->setFont(italic);
}
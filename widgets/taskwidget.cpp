#include "taskwidget.h"

TaskWidget::TaskWidget(AppState *state, QStackedWidget *stackWidget, QWidget *parent)
    : QWidget(parent), m_state(state), stack(stackWidget)
{
    bold.setBold(true);
    italic.setItalic(true);
    bolditalic.setBold(true);
    bolditalic.setItalic(true);

    QGridLayout *taskGridLayout = new QGridLayout(this);
    CSGedit = new QLabel("Current selected game : ...", this); // CSG mean Current Selected Game
    QLabel *choiceTask = new QLabel("Choose task :", this);
    QLabel *archive = new QLabel("Archive", this);
    QLabel *bdat = new QLabel("BDAT", this);
    QLabel *other = new QLabel("Other", this);
    QLabel *xb2only = new QLabel("Xenoblade 2 only", this);
    QLabel *xb1DEonly = new QLabel("Xenoblade DE only", this);

    QPushButton *backToGameList = new QPushButton("Back");
    connect(backToGameList, &QPushButton::clicked, this, [this]()
    {
        m_state->commandGame = "";
        m_state->archiveName = "";
        stack->setCurrentIndex(0);
    });

    buttonExtractArchive = new QPushButton("Extract Archive", this);
    connect(buttonExtractArchive, &QPushButton::clicked, this, [this]()
    {
        m_state->commandTask = "ExtractArchive";
        // ExtractArchiveDialog();
    });

    buttonReplaceArchive = new QPushButton("Replace Archive", this);
    connect(buttonReplaceArchive, &QPushButton::clicked, this, [this]()
    {
        //QMessageBox::information(this, "WIP", "This task isn't implemented yet.");
        m_state->commandTask = "ReplaceArchive";
        // ReplaceArchiveDialog();
    });

    buttonDecryptBdat = new QPushButton("Decrypt Bdat", this);
    connect(buttonDecryptBdat, &QPushButton::clicked, this, [this]()
    {
        m_state->commandTask = "DecryptBdat";
        // DecryptBdatDialog();
    });
    buttonBdatCodeGen = new QPushButton("Bdat code generator", this);
    buttonBdat2Html = new QPushButton("Bdat to HTML", this);
    buttonBdat2Json = new QPushButton("Bdat to JSON", this);
    buttonBdat2Psql = new QPushButton("Bdat to PSQL", this);
    buttonGenerateData = new QPushButton("Generate Data", this);
    buttonDescrambleScript = new QPushButton("Descramble Script", this);
    buttonExtractWilay = new QPushButton("Extract Wilay", this);
    buttonCreateBlade= new QPushButton("Create Blade", this);
    buttonReadSave = new QPushButton("Read Save", this);
    buttonDecompressIraSave  = new QPushButton("Decompress Ira Save", this);
    buttonGenerateDropTables = new QPushButton("Generate Drop Tables", this);

    backToGameList          ->setMaximumWidth(60);
    buttonExtractArchive    ->setMinimumWidth(200);
    buttonReplaceArchive    ->setMinimumWidth(200);
    buttonDecryptBdat       ->setMinimumWidth(200);
    buttonBdatCodeGen       ->setMinimumWidth(200);
    buttonBdat2Html         ->setMinimumWidth(200);
    buttonBdat2Json         ->setMinimumWidth(200);
    buttonBdat2Psql         ->setMinimumWidth(200);
    buttonGenerateData      ->setMinimumWidth(200);
    buttonDescrambleScript  ->setMinimumWidth(200);
    buttonExtractWilay      ->setMinimumWidth(200);
    buttonCreateBlade       ->setMinimumWidth(200);
    buttonReadSave          ->setMinimumWidth(200);
    buttonDecompressIraSave ->setMinimumWidth(200);
    buttonGenerateDropTables->setMinimumWidth(200);

    taskGridLayout->addWidget(CSGedit, 0, 0);
    taskGridLayout->addWidget(backToGameList, 0, 1, 2, 1);
    taskGridLayout->addWidget(choiceTask, 1, 0);
    taskGridLayout->addWidget(archive, 2, 0);
    taskGridLayout->addWidget(buttonExtractArchive,     3, 0);
    taskGridLayout->addWidget(buttonReplaceArchive,     4, 0);
    taskGridLayout->addWidget(bdat, 2, 1);
    taskGridLayout->addWidget(buttonDecryptBdat,        3, 1);
    taskGridLayout->addWidget(buttonBdatCodeGen,        4, 1);
    taskGridLayout->addWidget(buttonBdat2Html,          5, 1);
    taskGridLayout->addWidget(buttonBdat2Json,          6, 1);
    taskGridLayout->addWidget(buttonBdat2Psql,          7, 1);
    taskGridLayout->addWidget(buttonGenerateData,       8, 1);
    taskGridLayout->addWidget(other, 2, 2);
    taskGridLayout->addWidget(buttonDescrambleScript,   3, 2);
    taskGridLayout->addWidget(buttonExtractWilay,       4, 2);
    taskGridLayout->addWidget(xb2only, 2, 3);
    taskGridLayout->addWidget(buttonCreateBlade,        3, 3);
    taskGridLayout->addWidget(buttonReadSave,           4, 3);
    taskGridLayout->addWidget(buttonDecompressIraSave,  5, 3);
    taskGridLayout->addWidget(xb1DEonly, 2, 4);
    taskGridLayout->addWidget(buttonGenerateDropTables, 3, 4);

    choiceTask->setFont(bold);
    archive->setFont(italic);
    bdat->setFont(italic);
    other->setFont(italic);
    xb2only->setFont(italic);
    xb1DEonly->setFont(italic);
}

void TaskWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    applyGameState();
}

void TaskWidget::applyGameState()
{
    // Archive
    buttonExtractArchive->setEnabled(false);
    buttonReplaceArchive->setEnabled(false);
    // BDAT -> enabled by default
    buttonDecryptBdat->setEnabled(true);
    buttonBdatCodeGen->setEnabled(true);
    buttonBdat2Html->setEnabled(true);
    buttonBdat2Json->setEnabled(true);
    buttonBdat2Psql->setEnabled(true);
    buttonGenerateData->setEnabled(true);
    // Miscellaneous -> enabled by default
    buttonDescrambleScript->setEnabled(true);
    buttonExtractWilay->setEnabled(true);
    // Xenoblade 2 only
    buttonCreateBlade->setEnabled(false);
    buttonReadSave->setEnabled(false);
    buttonDecompressIraSave->setEnabled(false);
    // Xenoblade 1 DE only
    buttonGenerateDropTables->setEnabled(false);

    if (m_state->commandGame == "xb1") {
        // Nothing more to activate currently, as far as idk which task is doable
    }
    else if (m_state->commandGame == "xb1de") {
        buttonGenerateDropTables->setEnabled(true);
    }
    else if (m_state->commandGame == "xb2") {
        buttonExtractArchive->setEnabled(true);
        buttonReplaceArchive->setEnabled(true);
        buttonCreateBlade->setEnabled(true);
        buttonReadSave->setEnabled(true);
        buttonDecompressIraSave->setEnabled(true);
    }
    else if (m_state->commandGame == "xb3") {
        buttonExtractArchive->setEnabled(true);
        buttonReplaceArchive->setEnabled(true);
    }
    else if (m_state->commandGame == "xbx") {
        // Nothing more to activate currently, as far as idk which task is doable
    }
    else if (m_state->commandGame == "xbxde") {
        buttonExtractArchive->setEnabled(true);
        buttonReplaceArchive->setEnabled(true);
    }
    CSGedit->setText("Current selected game : " + m_state->fullGameName);
}

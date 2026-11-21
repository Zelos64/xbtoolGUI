#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    centralWidget(new QWidget(this))
{
    bold.setBold(true);
    italic.setItalic(true);
    bolditalic.setBold(true);
    bolditalic.setItalic(true);

    setCentralWidget(centralWidget);
    stack = new QStackedWidget(centralWidget); // stock all the menus
    QWidget *home = new QWidget();
    QGridLayout *gridLayout = new QGridLayout(home);
    QLabel *choiceGame = new QLabel("Choose game :", this);

    buttonXB1   = new QPushButton("Xenoblade 1", this);
    buttonXB1DE = new QPushButton("Xenoblade 1 DE", this);
    buttonXB2   = new QPushButton("Xenoblade 2", this);
    buttonXB3   = new QPushButton("Xenoblade 3", this);
    buttonXBX   = new QPushButton("Xenoblade X", this);
    buttonXBXDE = new QPushButton("Xenoblade X DE", this);

    connect(buttonXB1,   &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xb1");});
    connect(buttonXB1DE, &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xb1de");});
    connect(buttonXB2,   &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xb2");});
    connect(buttonXB3,   &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xb3");});
    connect(buttonXBX,   &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xbx");});
    connect(buttonXBXDE, &QPushButton::clicked, this, [this]{MainWindow::onHomeButtonClicked("xbxde");});

    buttonXB1   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXB1DE ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXB2   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXB3   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXBX   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonXBXDE ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    gridLayout->addWidget(choiceGame, 0, 0, 1, 2);
    gridLayout->addWidget(buttonXB1,        1, 0);
    gridLayout->addWidget(buttonXB1DE,      1, 1);
    gridLayout->addWidget(buttonXB2,        2, 0);
    gridLayout->addWidget(buttonXB3,        2, 1);
    gridLayout->addWidget(buttonXBX,        3, 0);
    gridLayout->addWidget(buttonXBXDE,      3, 1);

    stack->addWidget(home);

    QWidget *task = new QWidget();
    QGridLayout *taskGridLayout = new QGridLayout(task);
        // CSG mean Current Selected Game
        buttonCSGedit = new QLabel("Current selected game : ...", this);
            taskGridLayout->addWidget(buttonCSGedit, 0, 0);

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
                ExtractArchiveDialog();
            });

            buttonReplaceArchive = new QPushButton("Replace Archive", this);
            connect(buttonReplaceArchive, &QPushButton::clicked, this, [this]()
            {
                //QMessageBox::information(this, "WIP", "This task isn't implemented yet.");
                commandTask = "ReplaceArchive";
                ReplaceArchiveDialog();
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
                DecryptBdatDialog();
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

    stack->addWidget(task);
    stack->setCurrentIndex(0);

    setCentralWidget(stack);
    // resize(sizeHint()); will replace the line below when the layout task will be correctly defined
    setFixedSize(sizeHint());
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenRect = screen->availableGeometry();
    this->move(screenRect.center() - this->rect().center());
}

void MainWindow::onHomeButtonClicked(QString commandGame)
{
    if (commandGame == "xb1") {
        // Nothing to activate currently, as far as idk which task is doable
        buttonExtractArchive->setEnabled(false);
        buttonReplaceArchive->setEnabled(false);

        buttonDescrambleScript->setEnabled(false);
        buttonExtractWilay->setEnabled(false);

        buttonCreateBlade->setEnabled(false);
        buttonReadSave->setEnabled(false);
        buttonDecompressIraSave->setEnabled(false);

        buttonGenerateDropTables->setEnabled(false);
    }
    else if (commandGame == "xb1de") {
        buttonExtractArchive->setEnabled(false);
        buttonReplaceArchive->setEnabled(false);

        buttonDescrambleScript->setEnabled(false);
        buttonExtractWilay->setEnabled(false);

        buttonCreateBlade->setEnabled(false);
        buttonReadSave->setEnabled(false);
        buttonDecompressIraSave->setEnabled(false);

        buttonGenerateDropTables->setEnabled(true);
    }
    else if (commandGame == "xb2") {
        archiveName = "bf2";
        buttonExtractArchive->setEnabled(true);
        buttonReplaceArchive->setEnabled(true);

        buttonDescrambleScript->setEnabled(false);
        buttonExtractWilay->setEnabled(false);

        buttonCreateBlade->setEnabled(true);
        buttonReadSave->setEnabled(true);
        buttonDecompressIraSave->setEnabled(true);

        buttonGenerateDropTables->setEnabled(false);
    }
    else if (commandGame == "xb3") {
        archiveName = "bf3";
        buttonExtractArchive->setEnabled(true);
        buttonReplaceArchive->setEnabled(true);

        buttonDescrambleScript->setEnabled(false);
        buttonExtractWilay->setEnabled(false);

        buttonCreateBlade->setEnabled(false);
        buttonReadSave->setEnabled(false);
        buttonDecompressIraSave->setEnabled(false);

        buttonGenerateDropTables->setEnabled(false);
    }
    else if (commandGame == "xbx") {
        buttonExtractArchive->setEnabled(false);
        buttonReplaceArchive->setEnabled(false);

        buttonDescrambleScript->setEnabled(false);
        buttonExtractWilay->setEnabled(false);

        buttonCreateBlade->setEnabled(false);
        buttonReadSave->setEnabled(false);
        buttonDecompressIraSave->setEnabled(false);

        buttonGenerateDropTables->setEnabled(false);
    }
    else if (commandGame == "xbxde") {
        archiveName = "sts";
        buttonExtractArchive->setEnabled(true);
        buttonReplaceArchive->setEnabled(true);

        buttonDescrambleScript->setEnabled(false);
        buttonExtractWilay->setEnabled(false);

        buttonCreateBlade->setEnabled(false);
        buttonReadSave->setEnabled(false);
        buttonDecompressIraSave->setEnabled(false);

        buttonGenerateDropTables->setEnabled(false);
    }
    else {
        // must crash the software
    }

    buttonDecryptBdat->setEnabled(true);
    buttonBdatCodeGen->setEnabled(true);
    buttonBdat2Html->setEnabled(true);
    buttonBdat2Json->setEnabled(true);
    buttonBdat2Psql->setEnabled(true);
    buttonGenerateData->setEnabled(true);

    buttonCSGedit->setText("Current selected game : " + commandGame);
    stack->setCurrentIndex(1);
}

void MainWindow::ExtractArchiveDialog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Extract Archive");
    dialog.setMinimumWidth(750);
    dialog.setMaximumWidth(900);

    QLabel *arhlabel = new QLabel("ARH path:");
    QLabel *ardlabel = new QLabel("ARD path:");
    QLabel *outputArchiveLabel = new QLabel("Output directory :");

    QLineEdit *arhPathEdit = new QLineEdit();
    QLineEdit *ardPathEdit = new QLineEdit();
    QLineEdit *outputArchiveEdit = new QLineEdit();

    QPushButton *inputArchiveBrowse = new QPushButton("Set archive (.ard && .arh) location");
    QPushButton *outputArchiveBrowse = new QPushButton ("Set output directory");
    QPushButton *okButton = new QPushButton("OK");
    QPushButton *cancelButton = new QPushButton("Cancel");

    arhPathEdit->setReadOnly(true);
    ardPathEdit->setReadOnly(true);
    outputArchiveEdit->setReadOnly(true);

    QGridLayout *gridDialog = new QGridLayout(&dialog);
        gridDialog->addWidget(arhlabel,            0, 0);
        gridDialog->addWidget(ardlabel,            1, 0);
        gridDialog->addWidget(outputArchiveLabel,  2, 0);

        gridDialog->addWidget(arhPathEdit,         0, 1, 1, 4);
        gridDialog->addWidget(ardPathEdit,         1, 1, 1, 4);
        gridDialog->addWidget(outputArchiveEdit,   2, 1, 1, 4);

        gridDialog->addWidget(inputArchiveBrowse,  0, 5, 2, 2);
        gridDialog->addWidget(outputArchiveBrowse, 2, 5, 1, 2);

        gridDialog->addWidget(okButton,            4, 5);
        gridDialog->addWidget(cancelButton,        4, 6);

        arhPathEdit         ->setMinimumWidth(400);
        ardPathEdit         ->setMinimumWidth(400);
        outputArchiveEdit   ->setMinimumWidth(400);

        inputArchiveBrowse  ->setMinimumWidth(200);
        outputArchiveBrowse ->setMinimumWidth(200);
        okButton            ->setMinimumWidth(100);
        cancelButton        ->setMinimumWidth(100);

        arhPathEdit         ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        ardPathEdit         ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        outputArchiveEdit   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        inputArchiveBrowse  ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        outputArchiveBrowse ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        okButton            ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        cancelButton        ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QFileDialog fileDialog(&dialog);
    fileDialog.setWindowTitle("Add the .ard / .arh path");
    fileDialog.setViewMode(QFileDialog::Detail);
    fileDialog.setFileMode(QFileDialog::ExistingFile);
    fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
    fileDialog.setNameFilters({"Archives (*.ard *.arh)"});
    fileDialog.setDirectory(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));

    connect(inputArchiveBrowse, &QPushButton::clicked, &dialog, [&]()
    {
        if (fileDialog.exec() == QDialog::Accepted)
        {
            QStringList files = fileDialog.selectedFiles();
            if (!files.isEmpty())
            {
                QString inputArchive = files.first();
                QFileInfo fileInfo(inputArchive);               // Get file infos from the selection
                    QString fileName = fileInfo.fileName();         // "exemple.png"
                    QString baseName = fileInfo.baseName();         // "exemple"
                    QString extension = fileInfo.suffix();          // "png"
                    QString absolutePath = fileInfo.absolutePath(); // "/home/user/Documents"

                if (inputArchive.isEmpty())
                    { QMessageBox::warning(&dialog, "Missing files", "No file selected"); }
                else if (!QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".arh")) && QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".ard")))
                    { QMessageBox::warning(&dialog, "Missing file", ".arh missing"); }
                else if (QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".arh")) && !QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".ard")))
                    { QMessageBox::warning(&dialog, "Missing file", ".ard missing"); }
                else if (QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".arh")) && QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".ard")))
                {
                    arhPathEdit->setText(QDir(absolutePath).filePath(baseName + ".arh"));
                    ardPathEdit->setText(QDir(absolutePath).filePath(baseName + ".ard"));
                }
            }
        }
    });

    connect(outputArchiveBrowse, &QPushButton::clicked, &dialog, [&]()
    {
        QString outputFolder = QFileDialog::getExistingDirectory
        (
            &dialog,
            "Choose the directory for the archive's dump",
            QStandardPaths::writableLocation(QStandardPaths::HomeLocation) //Open the dialog at the user's folder
        );
        if (outputFolder.isEmpty())
            { QMessageBox::warning(&dialog, "Missing argument", "No folder selected"); }

        if (QDir(outputFolder).isEmpty()) { outputArchiveEdit->setText(outputFolder); }
        if (!QDir(outputFolder).isEmpty() && QMessageBox::question
        (
            &dialog, "Advice",
            "The folder isn't empty, are you sure to dump your archive here?",
            QMessageBox::Yes | QMessageBox::No
        ) == QMessageBox::Yes) { outputArchiveEdit->setText(outputFolder); }
    });

    connect(okButton, &QPushButton::clicked, &dialog, [&]()
    {
        if(arhPathEdit->text().isEmpty() || ardPathEdit->text().isEmpty() || outputArchiveEdit->text().isEmpty())
            { QMessageBox::warning(this, "Error", "At least one of the argument is empty."); }
        else { dialog.accept(); }
    });

    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted)
    {
        if (!QFileInfo::exists(programOGpath))
        {
            QMessageBox::critical(this, "Error", "XbTool.exe not found.");
            return;
        }
        else { qDebug() << "Launching..."; }

        commandUser.clear();
        commandUser << "-g" << commandGame
                    << "-t" << commandTask
                    << "-a" << arhPathEdit->text()
                            << ardPathEdit->text()
                    << "-o" << outputArchiveEdit->text(); //CLI command parsing is different for user and QProcess
        qDebug() << commandUser;
        qDebug().noquote() << commandUser;

        QDialog *progressDialog = new QDialog(this);
            progressDialog->setWindowTitle("XbTool - Extracting");
            progressDialog->setMinimumSize(500, 100);

            QVBoxLayout *layout = new QVBoxLayout(progressDialog);

            QProgressBar *progressBar = new QProgressBar(progressDialog);
                progressBar->setRange(0, 100);
                progressBar->setValue(0);
                layout->addWidget(progressBar);

            QProcess *process = new QProcess(progressDialog);
                QString stdoutBuffer;
                connect(process, &QProcess::readyReadStandardOutput, progressDialog, [=]() mutable
                {
                    stdoutBuffer += QString::fromLocal8Bit(process->readAllStandardOutput());
                    static QRegularExpression re("/.*?(\\d{1,3}(?:[.,]\\d+)?)\\s*%");
                    QRegularExpressionMatchIterator it = re.globalMatch(stdoutBuffer);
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
                        progressBar->setValue(qRound(lastValue));
                        progressBar->setFormat(QString::number(lastValue, 'f', 1) + " %");
                    }
                });

            QPushButton *closeBtn = new QPushButton("Close", progressDialog);
                closeBtn->setEnabled(false);
                layout->addWidget(closeBtn);
                connect(closeBtn, &QPushButton::clicked, progressDialog, &QDialog::accept);

            QPushButton *cancelBtn = new QPushButton("Cancel", progressDialog);
                layout->addWidget(cancelBtn);
                connect(cancelBtn, &QPushButton::clicked, progressDialog, [=]()
                {
                    if (process->state() == QProcess::Running) process->kill();
                    cancelBtn->setEnabled(false);
                    closeBtn->setEnabled(true);
                });

            connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), progressDialog, [=](int, QProcess::ExitStatus)
            {
                progressBar->setValue(100);
                progressBar->setFormat("100 %");
                cancelBtn->setEnabled(false);
                closeBtn->setEnabled(true);
            });

            process->start(programOGpath, commandUser);

        progressDialog->show();
    }
}

void MainWindow::ReplaceArchiveDialog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Replace Archive");
    dialog.setMinimumWidth(750);
    dialog.setMaximumWidth(900);

    QLabel *arhlabel = new QLabel("ARH path:");
    QLabel *ardlabel = new QLabel("ARD path:");
    QLabel *inputFileLabel = new QLabel("Input file :");
    QLabel *outputPathLabel = new QLabel("Output relative path :");

    QLineEdit *arhPathEdit = new QLineEdit();
    QLineEdit *ardPathEdit = new QLineEdit();
    QLineEdit *inputFileEdit = new QLineEdit();
    QLineEdit *outputPathEdit = new QLineEdit();

    QPushButton *inputArchiveBrowse = new QPushButton("Set archive (.ard && .arh) location");
    QPushButton *inputFileBrowse = new QPushButton ("Set input file");
    QPushButton *okButton = new QPushButton("OK");
    QPushButton *cancelButton = new QPushButton("Cancel");

    arhPathEdit        ->setReadOnly(true);
    ardPathEdit        ->setReadOnly(true);
    inputFileEdit      ->setReadOnly(true);
    outputPathEdit     ->setReadOnly(true);

    QGridLayout *gridDialog = new QGridLayout(&dialog);
        gridDialog->addWidget(arhlabel,           0, 0);
        gridDialog->addWidget(ardlabel,           1, 0);
        gridDialog->addWidget(inputFileLabel,     2, 0);
        gridDialog->addWidget(outputPathLabel,    3, 0);

        gridDialog->addWidget(arhPathEdit,        0, 1, 1, 2);
        gridDialog->addWidget(ardPathEdit,        1, 1, 1, 2);
        gridDialog->addWidget(inputFileEdit,      2, 1, 1, 2);
        gridDialog->addWidget(outputPathEdit,     3, 1, 1, 2);

        gridDialog->addWidget(inputArchiveBrowse, 0, 3, 2, 2);
        gridDialog->addWidget(inputFileBrowse,    2, 3, 1, 2);

        gridDialog->addWidget(okButton,           6, 3);
        gridDialog->addWidget(cancelButton,       6, 4);

    arhPathEdit        ->setMinimumWidth(300);
    ardPathEdit        ->setMinimumWidth(300);
    inputFileEdit      ->setMinimumWidth(300);
    outputPathEdit     ->setMinimumWidth(300);

    inputArchiveBrowse ->setMinimumWidth(200);
    inputFileBrowse    ->setMinimumWidth(200);
    okButton           ->setMinimumWidth(100);
    cancelButton       ->setMinimumWidth(100);

    arhPathEdit        ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ardPathEdit        ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    inputFileEdit      ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    outputPathEdit     ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    inputArchiveBrowse ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    inputFileBrowse    ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QFileDialog fileDialog(&dialog);
    fileDialog.setWindowTitle("Add the .ard / .arh path");
    fileDialog.setViewMode(QFileDialog::Detail);
    fileDialog.setFileMode(QFileDialog::ExistingFile);
    fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
    fileDialog.setNameFilters({"Archives (*.ard *.arh)"});
    fileDialog.setDirectory(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));

    connect(inputArchiveBrowse, &QPushButton::clicked, &dialog, [&]()
    {
        if (fileDialog.exec() == QDialog::Accepted)
        {
            QStringList files = fileDialog.selectedFiles();
            if (!files.isEmpty())
            {
                QString inputArchive = files.first();
                QFileInfo fileInfo(inputArchive);               // Get file infos from the selection
                    QString fileName = fileInfo.fileName();         // "exemple.png"
                    QString baseName = fileInfo.baseName();         // "exemple"
                    QString extension = fileInfo.suffix();          // "png"
                    QString absolutePath = fileInfo.absolutePath(); // "/home/user/Documents"

                if (inputArchive.isEmpty())
                    { QMessageBox::warning(&dialog, "Missing files", "No file selected"); }
                else if (!QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".arh")) && QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".ard")))
                    { QMessageBox::warning(&dialog, "Missing file", ".arh missing"); }
                else if (QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".arh")) && !QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".ard")))
                    { QMessageBox::warning(&dialog, "Missing file", ".ard missing"); }
                else if (QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".arh")) && QFileInfo::exists(QDir(absolutePath).filePath(baseName + ".ard")))
                {
                    arhPathEdit->setText(QDir(absolutePath).filePath(baseName + ".arh"));
                    ardPathEdit->setText(QDir(absolutePath).filePath(baseName + ".ard"));
                }
            }
        }
    });

    connect(inputFileBrowse, &QPushButton::clicked, &dialog, [&]()
    {
        QString inputFile = QFileDialog::getOpenFileName
        (
            &dialog,
            "Choose the file you want to add in the archive",
            QStandardPaths::writableLocation(QStandardPaths::HomeLocation) //Open the dialog at the user's folder
        );

        if (inputFile.isEmpty())
            { QMessageBox::warning(&dialog, "Missing argument", "No file selected"); }
        if (QFileInfo::exists(inputFile))
            { inputFileEdit->setText(inputFile); }
    });

    //outputFileEdit->setText(outputFilePath + inputFileName);
    //ask how work the ReplaceArchive task in the WTR or XSW on Discord...

    connect(okButton,     &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted)
    {
        if (!QFileInfo::exists(programOGpath))
        {
            QMessageBox::critical(this, "Error", "XbTool.exe not found.");
            return;
        }
        else { qDebug() << "Launching..."; }

        commandUser.clear();
        commandUser << "-g" << commandGame
                    << "-t" << commandTask
                    << "-a" << arhPathEdit->text()
                    << ardPathEdit->text()
                    << "-i" << inputFileEdit->text();
                    //<< "-o" << outputFileEdit->text(); //CLI command parsing is different for user and QProcess
        qDebug() << commandUser;
        qDebug().noquote() << commandUser;

        QDialog *progressDialog = new QDialog(this);
        progressDialog->setWindowTitle("XbTool - Extracting");
        progressDialog->setMinimumSize(500, 100);

        QVBoxLayout *layout = new QVBoxLayout(progressDialog);

        QProgressBar *progressBar = new QProgressBar(progressDialog);
        progressBar->setRange(0, 100);
        progressBar->setValue(0);
        layout->addWidget(progressBar);

        QProcess *process = new QProcess(progressDialog);
        QString stdoutBuffer;
        connect(process, &QProcess::readyReadStandardOutput, progressDialog, [=]() mutable
        {
            stdoutBuffer += QString::fromLocal8Bit(process->readAllStandardOutput());
            static QRegularExpression re("/.*?(\\d{1,3}(?:[.,]\\d+)?)\\s*%");
            QRegularExpressionMatchIterator it = re.globalMatch(stdoutBuffer);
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
                progressBar->setValue(qRound(lastValue));
                progressBar->setFormat(QString::number(lastValue, 'f', 1) + " %");
            }
        });

        QPushButton *closeBtn = new QPushButton("Close", progressDialog);
        closeBtn->setEnabled(false);
        layout->addWidget(closeBtn);
        connect(closeBtn, &QPushButton::clicked, progressDialog, &QDialog::accept);

        QPushButton *cancelBtn = new QPushButton("Cancel", progressDialog);
        layout->addWidget(cancelBtn);
        connect(cancelBtn, &QPushButton::clicked, progressDialog, [=]()
        {
            if (process->state() == QProcess::Running) process->kill();
            cancelBtn->setEnabled(false);
            closeBtn->setEnabled(true);
        });

        connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), progressDialog, [=](int, QProcess::ExitStatus)
        {
            progressBar->setValue(100);
            progressBar->setFormat("100 %");
            cancelBtn->setEnabled(false);
            closeBtn->setEnabled(true);
        });

        process->start(programOGpath, commandUser);

        progressDialog->show();
    }
}

void MainWindow::DecryptBdatDialog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Decrypt BDAT");
    dialog.setMinimumWidth(750);
    dialog.setMaximumWidth(900);

    QLabel *inputFileLabel = new QLabel("Input BDAT path :");
    QLabel *outputFileLabel = new QLabel("Output BDAT path :");

    QLineEdit *inputFileEdit = new QLineEdit();
    QLineEdit *outputFileEdit = new QLineEdit();

    QPushButton *inputFileBrowse = new QPushButton("Set input BDAT location");
    QPushButton *outputFileBrowse = new QPushButton ("Set output BDAT location");
    QPushButton *okButton = new QPushButton("OK");
    QPushButton *cancelButton = new QPushButton("Cancel");

    inputFileEdit    ->setReadOnly(true);
    outputFileEdit   ->setReadOnly(true);

    QGridLayout *gridDialog = new QGridLayout(&dialog);
        gridDialog->addWidget(inputFileLabel,   0, 0);
        gridDialog->addWidget(outputFileLabel,  1, 0);

        gridDialog->addWidget(inputFileEdit,    0, 1, 1, 2);
        gridDialog->addWidget(outputFileEdit,   1, 1, 1, 2);

        gridDialog->addWidget(inputFileBrowse,  0, 3, 1, 2);
        gridDialog->addWidget(outputFileBrowse, 1, 3, 1, 2);

        gridDialog->addWidget(okButton,         2, 3);
        gridDialog->addWidget(cancelButton,     2, 4);

    inputFileEdit    ->setMinimumWidth(300);
    outputFileEdit   ->setMinimumWidth(300);

    inputFileBrowse  ->setMinimumWidth(200);
    outputFileBrowse ->setMinimumWidth(200);
    okButton         ->setMinimumWidth(100);
    cancelButton     ->setMinimumWidth(100);

    inputFileEdit    ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    outputFileEdit   ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    inputFileBrowse  ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    outputFileBrowse ->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    connect(inputFileBrowse, &QPushButton::clicked, &dialog, [&]()
    {

    });

    // DecryptBdat - Decrypts a BDAT file or directory
        // DecryptBdat -i <input_file> [-o <output_file>]
        // DecryptBdat -i <input_dir>

    if (dialog.exec() == QDialog::Accepted)
    {
        if (!QFileInfo::exists(programOGpath))
        {
            QMessageBox::critical(this, "Error", "XbTool.exe not found.");
            return;
        }
        else { qDebug() << "Launching..."; }

        commandUser.clear();
        // commandUser << "-g" << commandGame
        //             << "-t" << commandTask
        //             << "-a" << arhPathEdit->text()
        //             << ardPathEdit->text()
        //             << "-o" << outputArchiveEdit->text(); //CLI command parsing is different for user and QProcess
        qDebug() << commandUser;
        qDebug().noquote() << commandUser;
    }
}

MainWindow::~MainWindow(){}

#include "../appstate.h"
#include "optionwidget.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QLayout>
#include <QFileDialog>
#include <QStandardPaths>
#include <QMessageBox>

OptionWidget::OptionWidget(QWidget *parent)
    : QWidget(parent)
{
}

OptionWidget *OptionWidget::SelectArchive(AppState *state, QWidget *parent)
{
    OptionWidget *option = new OptionWidget(parent);
    QLabel *arhlabel = new QLabel("ARH path:");
    QLabel *ardlabel = new QLabel("ARD path:");
    QLineEdit *arhPathEdit = new QLineEdit();
    QLineEdit *ardPathEdit = new QLineEdit();
    QPushButton *buttonArchiveBrowse = new QPushButton("Set archive (.ard && .arh) location");
    arhPathEdit->setReadOnly(true);
    ardPathEdit->setReadOnly(true);
    arhPathEdit->setMinimumWidth(400);
    ardPathEdit->setMinimumWidth(400);
    buttonArchiveBrowse->setMinimumWidth(200);
    arhPathEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ardPathEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    buttonArchiveBrowse->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    connect(buttonArchiveBrowse, &QPushButton::clicked, option, [=]()
    {
        QFileDialog fileDialog(option);
        fileDialog.setWindowTitle("Add the .ard / .arh path");
        fileDialog.setViewMode(QFileDialog::Detail);
        fileDialog.setFileMode(QFileDialog::ExistingFile);
        fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
        fileDialog.setNameFilters({"Archives (*.ard *.arh)"});
        fileDialog.setDirectory(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));

        if (fileDialog.exec() != QDialog::Accepted) return;
        QStringList files = fileDialog.selectedFiles();
        if (files.isEmpty()) return;

        QString inputArchive = files.first();
        QFileInfo fileInfo(inputArchive); // Get file infos from the selection
        QString baseName = fileInfo.baseName();
        QString absolutePath = fileInfo.absolutePath(); // "/home/user/Documents"
        QString arh = QDir(absolutePath).filePath(baseName + ".arh");
        QString ard = QDir(absolutePath).filePath(baseName + ".ard");

        if (inputArchive.isEmpty()) {
            QMessageBox::warning(parent, "Missing files", "No file selected");
        } else if (!QFileInfo::exists(arh) && QFileInfo::exists(ard)) {
            QMessageBox::warning(parent, "Missing file", ".arh missing");
        } else if (QFileInfo::exists(arh) && !QFileInfo::exists(ard)) {
            QMessageBox::warning(parent, "Missing file", ".ard missing");
        } else if (QFileInfo::exists(arh) && QFileInfo::exists(ard)) {
            state->currentExplorerDir = absolutePath;
            arhPathEdit->setText(arh);
            ardPathEdit->setText(ard);
        }
    });

    QGridLayout *gridDialog = new QGridLayout(option);
    gridDialog->addWidget(arhlabel, 0, 0);
    gridDialog->addWidget(ardlabel, 1, 0);
    gridDialog->addWidget(arhPathEdit, 0, 1, 1, 4);
    gridDialog->addWidget(ardPathEdit, 1, 1, 1, 4);
    gridDialog->addWidget(buttonArchiveBrowse, 0, 5, 2, 2);
    return option;
}

OptionWidget *OptionWidget::SelectBDAT(AppState *state, QWidget *parent)
{
    OptionWidget *option = new OptionWidget(parent);
    QLabel *inputBdatLabel = new QLabel("Input BDAT directory :");
    QLineEdit *inputBdatEdit = new QLineEdit();
    QPushButton *inputBdatBrowse = new QPushButton("Set input BDAT location");
    inputBdatEdit->setReadOnly(true);
    inputBdatEdit->setMinimumWidth(300);
    inputBdatBrowse->setMinimumWidth(200);
    inputBdatEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    inputBdatBrowse->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);



    QHBoxLayout *horizontalLayout = new QHBoxLayout(option);
    horizontalLayout->addWidget(inputBdatLabel);
    horizontalLayout->addWidget(inputBdatEdit);
    horizontalLayout->addWidget(inputBdatBrowse);
    return option;
}

OptionWidget *OptionWidget::SelectInput(AppState *state, QWidget *parent)
{
    OptionWidget *option = new OptionWidget(parent);
    QLabel *inputFileLabel = new QLabel("Input file :");
    QLineEdit *inputFileEdit = new QLineEdit();
    QPushButton *inputFileBrowse = new QPushButton("Set input file");
    inputFileEdit->setReadOnly(true);

    QHBoxLayout *horizontalLayout = new QHBoxLayout(option);
    horizontalLayout->addWidget(inputFileLabel);
    horizontalLayout->addWidget(inputFileEdit);
    horizontalLayout->addWidget(inputFileBrowse);
    return option;
}

OptionWidget *OptionWidget::SelectOutput(AppState *state, QWidget *parent)
{
    OptionWidget *option = new OptionWidget(parent);
    QLabel *outputArchiveLabel = new QLabel("Output directory :");
    QLineEdit *outputArchiveEdit = new QLineEdit();
    QPushButton *outputArchiveBrowse = new QPushButton("Set output directory");
    outputArchiveEdit->setReadOnly(true);
    outputArchiveEdit->setMinimumWidth(400);
    outputArchiveBrowse->setMinimumWidth(200);
    outputArchiveEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    outputArchiveBrowse->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QHBoxLayout *horizontalLayout = new QHBoxLayout(option);
    horizontalLayout->addWidget(outputArchiveLabel);
    horizontalLayout->addWidget(outputArchiveEdit);
    horizontalLayout->addWidget(outputArchiveBrowse);
    return option;
}

OptionWidget *OptionWidget::SelectFilter(AppState *state, QWidget *parent)
{
    return new OptionWidget(parent);
}

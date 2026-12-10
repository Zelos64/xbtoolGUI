#include "optionwidget.h"
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QLayout>

OptionWidget::OptionWidget(QWidget *parent)
    : QWidget(parent)
{
}

OptionWidget *OptionWidget::SelectArchive(QWidget *parent)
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

    QGridLayout *gridDialog = new QGridLayout(option);
    gridDialog->addWidget(arhlabel, 0, 0);
    gridDialog->addWidget(ardlabel, 1, 0);
    gridDialog->addWidget(arhPathEdit, 0, 1, 1, 4);
    gridDialog->addWidget(ardPathEdit, 1, 1, 1, 4);
    gridDialog->addWidget(buttonArchiveBrowse, 0, 2, 2, 4);
    return option;
}

OptionWidget *OptionWidget::SelectBDAT(QWidget *parent)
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

OptionWidget *OptionWidget::SelectInput(QWidget *parent)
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

OptionWidget *OptionWidget::SelectOutput(QWidget *parent)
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

OptionWidget *OptionWidget::SelectFilter(QWidget *parent)
{
    return new OptionWidget(parent);
}

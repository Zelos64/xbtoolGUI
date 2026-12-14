#ifndef APPSTATE_H
#define APPSTATE_H

#include <QString>
#include <QStringList>
#include <QDir>

struct AppState
{
    // Game
    QString commandGame;
    QString archiveName;
    QString fullGameName;
    // Task
    QString commandTask;
    QStringList requiredOptions;
    // Option
    QString optionArh;
    QString optionArd;
    QString optionBDAT;
    QString optionInput;
    QString optionOutput;
    QString optionFilter;
    //
    QStringList commandUser;
    // QString startDir;
    QString currentExplorerDir;
    QString programExePath = QDir("../../../../Xenoforge-dependencies/XbTool").absoluteFilePath("XbTool.exe"); // This path work only because it's a debug build

    void clearOptions()
    {
        // Game
        commandGame.clear();
        archiveName.clear();
        fullGameName.clear();
        // Task
        commandTask.clear();
        // Option
        optionArh.clear();
        optionArd.clear();
        optionBDAT.clear();
        optionInput.clear();
        optionOutput.clear();
        optionFilter.clear();
        //
        commandUser.clear();
        currentExplorerDir.clear();
        programExePath.clear();
    }

    QStringList buildCommand() const
    {
        QStringList args;
        args << "-g" << commandGame << "-t" << commandTask;
        if (!optionArh.isEmpty())    args << "-a" << optionArh << optionArd;
        if (!optionBDAT.isEmpty())   args << "-b" << optionBDAT;
        if (!optionInput.isEmpty())  args << "-i" << optionInput;
        if (!optionOutput.isEmpty()) args << "-o" << optionOutput;
        if (!optionFilter.isEmpty()) args << "-f" << optionFilter;
        return args;
    }

    // Renvoie le nom de la premiere option exigee mais vide, sinon une chaine vide.
    QString missingOption() const
    {
        for (const QString &option : requiredOptions) {
            if (option == "archive" && (optionArh.isEmpty() || optionArd.isEmpty()))
                return "l'archive (.ard / .arh)";
            if (option == "bdat" && optionBDAT.isEmpty())
                return "le dossier BDAT";
            if (option == "input" && optionInput.isEmpty())
                return "le fichier d'entree";
            if (option == "output" && optionOutput.isEmpty())
                return "le dossier de sortie";
        }
        return QString();
    }
};

#endif

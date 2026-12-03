#ifndef APPSTATE_H
#define APPSTATE_H

#include <QString>
#include <QStringList>
#include <QDir>

struct AppState
{
    QStringList commandUser;
    QString commandGame;
    QString commandTask;
    QString archiveName;
    QString commandBDAT;
    QString commandInput;
    QString fullGameName;
    QString currentExplorerFolder;
    QString programOGpath = QDir("../../../../Xenoforge-dependencies/XbTool").absoluteFilePath("XbTool.exe"); // This path work only because it's a debug build
};

#endif

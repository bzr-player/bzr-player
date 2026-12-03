#ifndef FILEINFOPARSER_H
#define FILEINFOPARSER_H

#include <QTableWidget>
#include "playlistitem.h"

class FileInfoParser {
public:
    FileInfoParser();

    static void updateFileInfo(QTableWidget *, const PlaylistItem *);

private:
    static void addInfo(QTableWidget *tableInfo, int *row, const QString &infoName, const QString &infoValue);

    static void addMultilineInfo(QTableWidget *tableInfo, int *row, const QString &infoName, const string &infoValue);

    static void showFmodSupportedTagsIfAny(QTableWidget *tableInfo, const PlaylistItem *playlistItem, int *row);
};

#endif // FILEINFOPARSER_H

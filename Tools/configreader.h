#ifndef CONFIGREADER_H
#define CONFIGREADER_H

#include <QObject>
#include <QSettings>
#include <QString>
#include <QMap>
#include <QList>
#include "Source/CommonHeader.h"

class ConfigReader : public QObject
{
    Q_OBJECT

public:
    explicit ConfigReader(const QString &filePath, QObject *parent = nullptr);
    void loadCharacters(const QString& iniPath, const QString& section);
    QString GetLastSystem() const;
    void setLastSystem(QString lastSystem);
    QString GetLastCharacter() const;
    QColor GetCustomBgColor() const;
    void SetCustomBgColor(QColor color);
    // 读取General部分
    QString getGameName() const;
    QString getGameType() const;

    // 读取Roms部分
    QString getProm() const;
    QString getArom() const;
    QString getBrom() const;
    QString getTrom() const;
    QString getMrom() const;
    QString getArm() const;
    QString getExArm() const;
    QString getTextrom() const;

    QString GetLastObjAddr() const;
    void setLastObjAddr(QString addresses);
    QString GetLastImagePackAddr() const;
    void setLastImagePackAddr(QString addresses);
    QString GetLastRoleAddr() const;
    void setLastRoleAddr(QString addresses);

    // 读取 character 部分，返回角色信息
    QList<RoleDisplay> getCharacters() const;

private:
    QSettings *settings;
    QList<RoleDisplay> characters;
    QString getValueAsString(const QString& key) const;
};

#include <QDirIterator>
#include <QFileInfo>
#include <QString>
#include <QStringList>
#include <QDebug>

class QtFileFinder {
public:
    QtFileFinder(const QString& path, const QString& filter = QString()) {
        QStringList filters;
        if (!filter.isEmpty()) {
            filters << filter;
        }
        iterator = new QDirIterator(path, filters, QDir::Files | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
    }

    ~QtFileFinder() {
        delete iterator;
    }

    bool FindNextFile() {
        if (iterator->hasNext()) {
            currentFile = iterator->next();
            return true;
        }
        return false;
    }

    QString GetFileName() const {
        return QFileInfo(currentFile).fileName();
    }

    QString GetFilePath() const {
        return currentFile;
    }

    qint64 GetFileSize() const {
        return QFileInfo(currentFile).size();
    }

    bool IsDirectory() const {
        return QFileInfo(currentFile).isDir();
    }

private:
    QDirIterator* iterator;
    QString currentFile;
};

#endif // CONFIGREADER_H

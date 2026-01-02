#ifndef PROGRAMDATABASE_H
#define PROGRAMDATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariantList>
#include <QCoreApplication>
#include <QDir>
#include <QDebug>
#include <QUrl>
#include "rammodel.h"
#include "cpu.h"


class ProgramDatabase : public QObject
{
    Q_OBJECT
public:
    explicit ProgramDatabase(QObject *parent = nullptr);
    ~ProgramDatabase();

    void init();
    Q_INVOKABLE QVariantList getPrograms();
    Q_INVOKABLE bool loadProgram(int programId, RamModel *ram, CPU* cpu);
    bool saveProgram(const QString &name, const QString &description, RamModel *ram);
signals:
    void errorOccurred(QString title, QString message);
private:
    QSqlDatabase m_db;
};

#endif // PROGRAMDATABASE_H

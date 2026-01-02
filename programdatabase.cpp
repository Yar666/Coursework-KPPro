#include "programdatabase.h"

ProgramDatabase::ProgramDatabase(QObject *parent)
    : QObject{parent}
{
    init();
}
ProgramDatabase::~ProgramDatabase(){
    if (m_db.isOpen()) m_db.close();
}
void ProgramDatabase::init(){
    QString path = QCoreApplication::applicationDirPath();
    QString dbPath = path + "/cpu_programs.db";
    if (!QFile::exists(dbPath)) {
        QString errorMsg = "File 'cpu_programs.db' not found at:\n" + dbPath +
                           "\n\nThe library will be unavailable.";
        qCritical() << errorMsg;
        QTimer::singleShot(0, this, [this, errorMsg]() {
            emit errorOccurred("Database Error", errorMsg);
        });
        return;
    }
    QUrl url(dbPath);
    QString localPath = url.isLocalFile() ? url.toLocalFile() : dbPath;

    if (m_db.isOpen() && m_db.databaseName() == localPath) return;

    if (m_db.isOpen()) m_db.close();
    if (!QSqlDatabase::contains("qt_sql_default_connection")) {
        m_db = QSqlDatabase::addDatabase("QSQLITE");
    } else {
        m_db = QSqlDatabase::database("qt_sql_default_connection");
    }

    m_db.setDatabaseName(localPath);

    if (!m_db.open()) {
        QString err = "Error opening database: " + m_db.lastError().text();
        qCritical() << err;
        QTimer::singleShot(0, this, [this, err]() {
            emit errorOccurred("Connection Error", err);
        });
        return;
    }

    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS programs ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "name TEXT, "
               "description TEXT)");

    query.exec("CREATE TABLE IF NOT EXISTS memory_dump ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "program_id INTEGER, "
               "address INTEGER, "
               "value INTEGER, "
               "mode INTEGER, "
               "FOREIGN KEY(program_id) REFERENCES programs(id) ON DELETE CASCADE)");

}
bool ProgramDatabase::saveProgram(const QString &name, const QString &description, RamModel *ram) {
    if (!ram || !m_db.isOpen()) return false;
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM programs WHERE name = :name");
    checkQuery.bindValue(":name", name);

    if (checkQuery.exec() && checkQuery.next()) {
        if (checkQuery.value(0).toInt() > 0) {
            return false;
        }
    } else {
        qWarning() << "Database check failed:" << checkQuery.lastError().text();
        return false;
    }
    m_db.transaction();
    QSqlQuery query;
    query.prepare("INSERT INTO programs (name, description) VALUES (:name, :desc)");
    query.bindValue(":name", name);
    query.bindValue(":desc", description);

    if (!query.exec()) {
        qWarning() << "Save failed (maybe duplicate name):" << query.lastError().text();
        m_db.rollback();
        return false;
    }

    int programId = query.lastInsertId().toInt();

    query.prepare("INSERT INTO memory_dump (program_id, address, value, mode) VALUES (:pid, :addr, :val, :mode)");

    for (int i = 0; i < ram->getAmountOfCell()-1; ++i) {
        int val = ram->getData(i);
        int mode = ram->data(ram->index(i,0), RamModel::DisplayMode).toInt();

        if (val != 0) {
            query.bindValue(":pid", programId);
            query.bindValue(":addr", i);
            query.bindValue(":val", val);
            query.bindValue(":mode", mode);
            query.exec();
        }
    }

    m_db.commit();
    return true;
}
Q_INVOKABLE QVariantList ProgramDatabase::getPrograms(){
    QVariantList list;
    if (!m_db.isOpen()) return list;

    QSqlQuery query("SELECT * FROM programs ORDER BY id DESC");
    while (query.next()) {
        QVariantMap map;
        map["id"] = query.value("id");
        map["name"] = query.value("name");
        map["description"] = query.value("description");
        list.append(map);
    }
    return list;
}
Q_INVOKABLE bool ProgramDatabase::loadProgram(int programId, RamModel *ram, CPU* cpu){
    if (!ram || !m_db.isOpen()) return false;

    ram->clear();
    cpu->reset();
    QSqlQuery query;
    query.prepare("SELECT address, value, mode FROM memory_dump WHERE program_id = :id");
    query.bindValue(":id", programId);

    if (!query.exec()) return false;

    m_db.transaction();
    while (query.next()) {
        int addr = query.value("address").toInt();
        int val = query.value("value").toInt();
        int mode = query.value("mode").toInt();
        ram->setDataInCell(addr, val, static_cast<AppTypes::DisplayDataModes>(mode));
    }
    m_db.commit();
    return true;
}

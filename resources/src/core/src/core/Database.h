#pragma once
#include <QString>
#include <QSqlDatabase>

class Database {
public:
    explicit Database(const QString& filePath);
    ~Database();
    bool open();
    QSqlDatabase& db() { return m_db; }
    void close();
private:
    QString m_path;
    QSqlDatabase m_db;
    bool applySchema();
};

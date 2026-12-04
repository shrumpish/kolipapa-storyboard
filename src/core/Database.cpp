#include "Database.h"
#include <QFile>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QCoreApplication>

Database::Database(const QString& p) : m_path(p) {}
Database::~Database() { close(); }

bool Database::open() {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(m_path);
    if (!m_db.open()) { qWarning() << "DB open failed:" << m_db.lastError().text(); return false; }
    QSqlQuery q(m_db);
    q.exec("PRAGMA foreign_keys = ON");
    q.exec("PRAGMA journal_mode = WAL");
    return applySchema();
}

void Database::close() { if (m_db.isOpen()) m_db.close(); }

bool Database::applySchema() {
    QFile f("resources/schema.sql");
    if (!f.open(QIODevice::ReadOnly)) {
        // Fallback: schema may be in executable dir
        QFile f2(QCoreApplication::applicationDirPath() + "/resources/schema.sql");
        if (!f2.open(QIODevice::ReadOnly)) { qWarning() << "schema.sql not found"; return false; }
        const QString sql = QString::fromUtf8(f2.readAll());
        QSqlQuery q(m_db);
        for (const QString& stmt : sql.split(';', Qt::SkipEmptyParts)) {
            if (stmt.trimmed().isEmpty()) continue;
            if (!q.exec(stmt.trimmed())) { qWarning() << q.lastError().text(); return false; }
        }
        return true;
    }
    const QString sql = QString::fromUtf8(f.readAll());
    QSqlQuery q(m_db);
    for (const QString& stmt : sql.split(';', Qt::SkipEmptyParts)) {
        if (stmt.trimmed().isEmpty()) continue;
        if (!q.exec(stmt.trimmed())) { qWarning() << q.lastError().text(); return false; }
    }
    return true;
}

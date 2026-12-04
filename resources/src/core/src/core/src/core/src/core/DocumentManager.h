#pragma once
#include "Document.h"
#include "Database.h"
#include <memory>

class DocumentManager {
public:
    explicit DocumentManager(const QString& dbPath);
    bool loadOrCreateDemoProject();
    Project& project() { return m_project; }
    qint64 saveNewStroke(const Stroke& s);
private:
    std::unique_ptr<Database> m_db;
    Project m_project;
    bool loadFromDb();
    void seedDemo();
};

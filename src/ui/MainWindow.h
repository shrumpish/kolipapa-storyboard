#pragma once
#include <QMainWindow>
#include "core/DocumentManager.h"

class PanelGrid;
class PanelCanvas;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(const QString& dbPath, QWidget* parent = nullptr);
private:
    DocumentManager m_doc;
    PanelGrid* m_grid = nullptr;
    PanelCanvas* m_canvas = nullptr;
};

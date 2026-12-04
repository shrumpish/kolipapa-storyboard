#include "MainWindow.h"
#include "PanelGrid.h"
#include "render/PanelCanvas.h"
#include <QSplitter>
#include <QStatusBar>

MainWindow::MainWindow(const QString& dbPath, QWidget* parent)
    : QMainWindow(parent), m_doc(dbPath) {
    m_doc.loadOrCreateDemoProject();
    auto* splitter = new QSplitter(Qt::Horizontal, this);
    m_grid = new PanelGrid(splitter);
    m_canvas = new PanelCanvas(&m_doc, splitter);
    splitter->addWidget(m_grid);
    splitter->addWidget(m_canvas);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 4);
    setCentralWidget(splitter);
    connect(m_grid, &PanelGrid::panelSelected, m_canvas, &PanelCanvas::setPanel);
    QVector<QPair<qint64, QString>> panels;
    int n = 1;
    for (const auto& sc : m_doc.project().scenes)
        for (const auto& pa : sc.panels)
            panels.push_back({pa.id, QString("Panel %1").arg(n++)});
    m_grid->setPanels(panels);
    if (!panels.isEmpty()) m_canvas->setPanel(panels.first().first);
    setWindowTitle("Storyboard Studio");
    resize(1400, 900);
    statusBar()->showMessage("Draw with left mouse button. Strokes save automatically.");
}

#include "PanelGrid.h"
#include <QVBoxLayout>
#include <QLabel>

PanelGrid::PanelGrid(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    auto* title = new QLabel("Panels");
    title->setStyleSheet("font-weight:bold; padding:4px;");
    layout->addWidget(title);
    m_list = new QListWidget(this);
    m_list->setViewMode(QListView::IconMode);
    m_list->setResizeMode(QListView::Adjust);
    m_list->setMovement(QListView::Static);
    m_list->setSpacing(6);
    m_list->setIconSize(QSize(160, 100));
    m_list->setGridSize(QSize(180, 130));
    layout->addWidget(m_list, 1);
    connect(m_list, &QListWidget::itemSelectionChanged, this, [this]{
        auto* item = m_list->currentItem();
        if (item) emit panelSelected(item->data(Qt::UserRole).toLongLong());
    });
}

void PanelGrid::setPanels(const QVector<QPair<qint64, QString>>& panels) {
    m_list->clear();
    for (const auto& [id, label] : panels) {
        auto* it = new QListWidgetItem(label);
        it->setData(Qt::UserRole, id);
        m_list->addItem(it);
    }
    if (m_list->count() > 0) m_list->setCurrentRow(0);
}

#include <stdexcept>
#pragma once
#include <QWidget>
#include <QListWidget>

class PanelGrid : public QWidget {
    Q_OBJECT
public:
    explicit PanelGrid(QWidget* parent = nullptr);
    void setPanels(const QVector<QPair<qint64, QString>>& panels);
signals:
    void panelSelected(qint64 panelId);
private:
    QListWidget* m_list;
};

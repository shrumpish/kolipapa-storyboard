#pragma once
#include <QWidget>
#include <QImage>
#include "core/Document.h"

class DocumentManager;

class PanelCanvas : public QWidget {
    Q_OBJECT
public:
    explicit PanelCanvas(DocumentManager* doc, QWidget* parent = nullptr);
    void setPanel(qint64 panelId);
    qint64 panelId() const { return m_panelId; }
signals:
    void strokeCommitted(qint64 panelId);
protected:
    void paintEvent(QPaintEvent*) override;
    void resizeEvent(QResizeEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;
private:
    void ensureBufferSize();
    void redrawAll();
    void commitStroke();
    DocumentManager* m_doc;
    qint64 m_panelId = -1;
    QImage m_buffer;
    Stroke m_current;
    bool m_drawing = false;
};

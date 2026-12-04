#include "PanelCanvas.h"
#include "StrokeRenderer.h"
#include "core/DocumentManager.h"
#include <QPainter>
#include <QMouseEvent>

PanelCanvas::PanelCanvas(DocumentManager* d, QWidget* parent)
    : QWidget(parent), m_doc(d) {
    setAttribute(Qt::WA_OpaquePaintEvent);
    setMinimumSize(320, 200);
}

void PanelCanvas::setPanel(qint64 id) {
    m_panelId = id;
    m_buffer = QImage();
    ensureBufferSize();
    update();
}

void PanelCanvas::ensureBufferSize() {
    if (m_buffer.size() == size() && !m_buffer.isNull()) return;
    m_buffer = QImage(size(), QImage::Format_ARGB32_Premultiplied);
    redrawAll();
}

void PanelCanvas::redrawAll() {
    if (m_buffer.isNull()) return;
    m_buffer.fill(Qt::white);
    if (m_panelId < 0) return;
    QPainter p(&m_buffer);
    p.setRenderHint(QPainter::Antialiasing);
    for (const auto& sc : m_doc->project().scenes)
        for (const auto& pa : sc.panels)
            if (pa.id == m_panelId)
                for (const auto& la : pa.layers)
                    if (la.visible)
                        for (const auto& s : la.strokes)
                            StrokeRenderer::drawStroke(&p, s);
}

void PanelCanvas::resizeEvent(QResizeEvent*) { m_buffer = QImage(); ensureBufferSize(); }

void PanelCanvas::paintEvent(QPaintEvent*) {
    ensureBufferSize();
    QPainter p(this);
    p.drawImage(0, 0, m_buffer);
    if (m_drawing) {
        p.setRenderHint(QPainter::Antialiasing);
        StrokeRenderer::drawStroke(&p, m_current);
    }
}

void PanelCanvas::mousePressEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton || m_panelId < 0) return;
    m_drawing = true;
    m_current = Stroke{};
    m_current.colorRGBA = 0xFF000000;
    m_current.width = 4.0f;
    m_current.points.push_back({float(e->position().x()), float(e->position().y()), 1.0f});
    update();
}

void PanelCanvas::mouseMoveEvent(QMouseEvent* e) {
    if (!m_drawing) return;
    m_current.points.push_back({float(e->position().x()), float(e->position().y()), 1.0f});
    update();
}

void PanelCanvas::mouseReleaseEvent(QMouseEvent*) {
    if (!m_drawing) return;
    m_drawing = false;
    if (m_current.points.size() > 1) commitStroke();
    m_current = Stroke{};
    update();
}

void PanelCanvas::commitStroke() {
    for (auto& sc : m_doc->project().scenes)
        for (auto& pa : sc.panels)
            if (pa.id == m_panelId && !pa.layers.isEmpty()) {
                Layer& layer = pa.layers.front();
                m_current.layerId = layer.id;
                m_current.zOrder = layer.strokes.size();
                qint64 id = m_doc->saveNewStroke(m_current);
                if (id > 0) {
                    m_current.id = id;
                    layer.strokes.push_back(m_current);
                    QPainter p(&m_buffer);
                    p.setRenderHint(QPainter::Antialiasing);
                    StrokeRenderer::drawStroke(&p, m_current);
                    emit strokeCommitted(m_panelId);
                }
                return;
            }
}

#include "StrokeRenderer.h"
#include <QPainterPath>

void StrokeRenderer::drawStroke(QPainter* p, const Stroke& s) {
    if (s.points.size() < 2) return;
    QPainterPath path;
    path.moveTo(s.points[0].x, s.points[0].y);
    for (int i = 1; i < s.points.size(); ++i)
        path.lineTo(s.points[i].x, s.points[i].y);
    QColor c = QColor::fromRgba(QRgb(s.colorRGBA));
    QPen pen(c, s.width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p->setPen(pen);
    p->setBrush(Qt::NoBrush);
    p->drawPath(path);
}

#pragma once
#include "core/Document.h"
#include <QPainter>

class StrokeRenderer {
public:
    static void drawStroke(QPainter* p, const Stroke& s);
};

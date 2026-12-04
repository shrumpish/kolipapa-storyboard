#pragma once
#include <QString>
#include <QVector>
#include <QByteArray>
#include <cstring>
#include <cstdint>
#include <stdexcept>
#include <algorithm>

struct StrokePoint { float x = 0, y = 0, pressure = 1.0f; };

struct Stroke {
    qint64 id = -1;
    qint64 layerId = -1;
    int zOrder = 0;
    uint32_t colorRGBA = 0xFF000000;
    float width = 4.0f;
    QVector<StrokePoint> points;
};

struct Layer {
    qint64 id = -1, panelId = -1;
    QString name; int sortOrder = 0;
    QString kind = "vector";
    float opacity = 1.0f; bool visible = true;
    QVector<Stroke> strokes;
};

struct Panel {
    qint64 id = -1, sceneId = -1;
    int sortOrder = 0, durationFrames = 24;
    QVector<Layer> layers;
};

struct Scene {
    qint64 id = -1, projectId = -1;
    QString name; int sortOrder = 0;
    QVector<Panel> panels;
};

struct Project { qint64 id = -1; QString name; QVector<Scene> scenes; };

inline QByteArray serializePoints(const QVector<StrokePoint>& pts) {
    QByteArray out; out.resize(pts.size() * 12);
    char* p = out.data();
    for (const auto& s : pts) {
        std::memcpy(p, &s.x, 4); p += 4;
        std::memcpy(p, &s.y, 4); p += 4;
        std::memcpy(p, &s.pressure, 4); p += 4;
    }
    return out;
}

inline QVector<StrokePoint> deserializePoints(const QByteArray& d) {
    QVector<StrokePoint> out; out.reserve(d.size() / 12);
    const char* p = d.constData();
    for (int i = 0; i < d.size() / 12; ++i) {
        StrokePoint s;
        std::memcpy(&s.x, p, 4); p += 4;
        std::memcpy(&s.y, p, 4); p += 4;
        std::memcpy(&s.pressure, p, 4); p += 4;
        out.push_back(s);
    }
    return out;
}

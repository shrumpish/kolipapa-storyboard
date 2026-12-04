#include "DocumentManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DocumentManager::DocumentManager(const QString& p) : m_db(std::make_unique<Database>(p)) {}

bool DocumentManager::loadOrCreateDemoProject() {
    if (!m_db->open()) return false;
    QSqlQuery q(m_db->db());
    q.exec("SELECT COUNT(*) FROM projects");
    q.next();
    if (q.value(0).toInt() == 0) seedDemo();
    return loadFromDb();
}

void DocumentManager::seedDemo() {
    QSqlQuery q(m_db->db());
    q.prepare("INSERT INTO projects(name) VALUES(?)");
    q.addBindValue("Untitled Storyboard"); q.exec();
    qint64 pid = q.lastInsertId().toLongLong();
    q.prepare("INSERT INTO scenes(project_id, name, sort_order) VALUES(?,?,0)");
    q.addBindValue(pid); q.addBindValue("Scene 1"); q.exec();
    qint64 sid = q.lastInsertId().toLongLong();
    for (int i = 0; i < 3; ++i) {
        q.prepare("INSERT INTO panels(scene_id, sort_order, duration_frames) VALUES(?,?,24)");
        q.addBindValue(sid); q.addBindValue(i); q.exec();
        qint64 panId = q.lastInsertId().toLongLong();
        q.prepare("INSERT INTO layers(panel_id, name, sort_order, kind) VALUES(?,?,0,'vector')");
        q.addBindValue(panId); q.addBindValue("Drawing 1"); q.exec();
    }
}

bool DocumentManager::loadFromDb() {
    QSqlQuery q(m_db->db());
    q.exec("SELECT id, name FROM projects LIMIT 1");
    if (!q.next()) return false;
    m_project = {};
    m_project.id = q.value(0).toLongLong();
    m_project.name = q.value(1).toString();
    qint64 pid = m_project.id;
    QSqlQuery sc(m_db->db());
    sc.prepare("SELECT id, name, sort_order FROM scenes WHERE project_id=? ORDER BY sort_order");
    sc.addBindValue(pid); sc.exec();
    while (sc.next()) {
        Scene s; s.id = sc.value(0).toLongLong(); s.projectId = pid;
        s.name = sc.value(1).toString(); s.sortOrder = sc.value(2).toInt();
        QSqlQuery pa(m_db->db());
        pa.prepare("SELECT id, sort_order, duration_frames FROM panels WHERE scene_id=? ORDER BY sort_order");
        pa.addBindValue(s.id); pa.exec();
        while (pa.next()) {
            Panel p; p.id = pa.value(0).toLongLong(); p.sceneId = s.id;
            p.sortOrder = pa.value(1).toInt(); p.durationFrames = pa.value(2).toInt();
            QSqlQuery la(m_db->db());
            la.prepare("SELECT id, name, sort_order, kind, opacity, visible FROM layers WHERE panel_id=? ORDER BY sort_order");
            la.addBindValue(p.id); la.exec();
            while (la.next()) {
                Layer l; l.id = la.value(0).toLongLong(); l.panelId = p.id;
                l.name = la.value(1).toString(); l.sortOrder = la.value(2).toInt();
                l.kind = la.value(3).toString(); l.opacity = la.value(4).toFloat();
                l.visible = la.value(5).toInt() != 0;
                QSqlQuery st(m_db->db());
                st.prepare("SELECT id, z_order, color_rgba, width, points FROM strokes WHERE layer_id=? ORDER BY z_order");
                st.addBindValue(l.id); st.exec();
                while (st.next()) {
                    Stroke stroke; stroke.id = st.value(0).toLongLong();
                    stroke.layerId = l.id; stroke.zOrder = st.value(1).toInt();
                    stroke.colorRGBA = static_cast<uint32_t>(st.value(2).toUInt());
                    stroke.width = st.value(3).toFloat();
                    stroke.points = deserializePoints(st.value(4).toByteArray());
                    l.strokes.push_back(stroke);
                }
                p.layers.push_back(l);
            }
            s.panels.push_back(p);
        }
        m_project.scenes.push_back(s);
    }
    return true;
}

qint64 DocumentManager::saveNewStroke(const Stroke& s) {
    QSqlQuery q(m_db->db());
    q.prepare("INSERT INTO strokes(layer_id, z_order, color_rgba, width, points) VALUES(?,?,?,?,?)");
    q.addBindValue(s.layerId); q.addBindValue(s.zOrder);
    q.addBindValue(static_cast<quint32>(s.colorRGBA));
    q.addBindValue(s.width); q.addBindValue(serializePoints(s.points));
    if (!q.exec()) { qWarning() << q.lastError().text(); return -1; }
    return q.lastInsertId().toLongLong();
}

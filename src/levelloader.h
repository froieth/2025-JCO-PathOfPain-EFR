/**
  Déclaration de la classe levelloader.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#ifndef PATHOFPAIN_LEVELLOADER_H
#define PATHOFPAIN_LEVELLOADER_H

#include <QCoreApplication>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QDir>
#include <QPointF>
#include <QRectF>

struct LevelData {
    QPointF playerStart;
    QList<QPointF> spikes;
    QList<QPointF> fire;
    QPointF finishDoor;
    QList<QPointF> platforms;
    QList<QPointF> laser;
    QList<QPointF> laserNonStop;

    struct TriggerData {
        QString type;
        QRectF zone;
        QPointF spikeSpawnPos;
        QPointF newDoorPos;
        QPointF laserSpawnPos;
        int nonStop;

        QRectF triggerZone;        // Zone du nouveau trigger
        QPointF triggerLaserPos;   // Position du laser à spawner
        int triggerLaserNonStop;   // Type de laser (0 = normal, 1 = non-stop)

    };

    QList<TriggerData> triggers;
};

class LevelLoader {
public:
    static LevelData loadLevel(int levelNumber);
};

#endif //PATHOFPAIN_LEVELLOADER_H

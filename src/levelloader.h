/**
  \file
  \brief    Déclaration de la classe levelloader.
  \author   Ethan Froidevaux
  \date     mars 2026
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

// Structure des données du fichier texte décrypté
struct LevelData {
    QPointF playerStart;
    QList<QPointF> spikes;
    QList<QPointF> fire;
    QPointF finishDoor;
    QPointF finishKey;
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
        QRectF triggerZone;
        QPointF triggerLaserPos;
        int triggerLaserNonStop;
        int floorIndex;              // Index du morceau de sol à déplacer (0-14)
        QPointF floorTargetPos;      // Position cible
        double floorSpeed;           // Vitesse de déplacement
        int platformIndex;              // Index du morceau de sol à déplacer (0-14)
        QPointF platformTargetPos;      // Position cible
        double platformSpeed;
        int delayMs = 0;
        int bossIndex = 0;
        bool bossFlipped = false;
        QPointF bossTargetPos;
        double  bossSpeed = 0.0;
        QString bossAnimationType;
        int bossAnimFrameDuration = 150;
        QString soundPath;
        int     soundDelayMs = 0;
        float   soundVolume  = 1.0f;
    };

    QList<TriggerData> triggers;

    struct BossData {
        QPointF pos;
        double  scale = 5.0; // taille par défaut
    };
    QList<BossData> bosses;
};

/**
 * @brief Class permettant de décrypter un fichier texte de création de niveau
 */
class LevelLoader {
public:
    static LevelData loadLevel(int levelNumber);
};

#endif //PATHOFPAIN_LEVELLOADER_H

/**
  \file
  \brief    Déclaration de la classe level.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#ifndef PATHOFPAIN_LEVEL_H
#define PATHOFPAIN_LEVEL_H

#include <QSoundEffect>

#include "boss.h"
#include "gamescene.h"
#include "obstacle.h"
#include "sprite.h"
#include "FinishPoint.h"
#include "trigger.h"

/**
 * @brief Classe qui permet de créer les niveaux
 */
class level : public QObject{
    Q_OBJECT
public:
    void load(GameScene* scene, Sprite* pPersonnage, int level, int nbreLevel);
    void animationEnd(GameScene* scene);
    void clear(GameScene* scene);
    void deleteTraps(GameScene* scene);
    QList<Sprite*> getTraps();
    QList<Sprite*> getBosses();
    QList<Trigger*> getTriggers();
    Sprite* getFinishDoor() {
        return pFinishDoor;
    }
    Sprite* getFinishKey() {
        return pFinishKey;
    }

    struct MovingFloor {
        Sprite* floor;
        QPointF targetPos;
        double speed;
        bool isMoving;
        bool soundPlayed = false;
    };

    struct MovingPlatform {
        Sprite* platform = nullptr;
        QPointF targetPos;
        double speed = 0.0;
        bool isMoving = false;
    };

    struct MovingBoss {
        Sprite *boss = nullptr;
        QPointF targetPos;
        double speed = 0.0;
        bool isMoving = false;
        bool walkStarted = false;
    };

    QList<MovingBoss> m_movingBosses;
    QList<MovingFloor> m_movingFloors;
    QList<MovingPlatform> m_movingPlatforms;
    bool updateMovingFloor(Sprite *pPersonnage);
    void updateMovingPlatforms();
    void updateMovingBosses();
    bool inversed = false;
    void pauseTimers();
    void resumeTimers();

    signals:
        void playBossFightMusic();
private:
    QList<QTimer*> m_activeTimers;
    QSoundEffect* m_soundBrick = nullptr;
    obstacle* pObstacle = new obstacle();
    QList<Sprite*> m_traps;
    QList<Sprite*> m_flammes;
    QList<Trigger*> m_triggers;
    QList<Sprite*> m_platforms;
    QList<Sprite*> m_murs;
    FinishPoint *pFinishPoint = new FinishPoint();
    boss *cBoss = new boss();
    Sprite* pFinishDoor = nullptr;
    Sprite* pFinishKey = nullptr;
    QList<Sprite*> m_bosses;
    QList<Sprite*> m_level_affichage;
    Sprite* m_pLevelNumberAcutal = nullptr;
    bool m_cleared = false;
    const int EPAISSEUR_MUR = 100;
    const int EPAISSEUR_SOL = 320;
    const int HAUTEUR_LVL_1 = 459;
    const Qt::GlobalColor COULEUR_MUR = Qt::white;
};

#endif // PATHOFPAIN_LEVEL_H





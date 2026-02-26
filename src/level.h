/**
  Déclaration de la classe sprite.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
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

class level {
public:
    void load(GameScene* scene, Sprite* pPersonnage, int level, int nbreLevel);
    void animationEnd(GameScene* scene);
    void clear(GameScene* scene);
    void deleteTraps(GameScene* scene);
    QList<Sprite*> getTraps();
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
    };
    QList<MovingFloor> m_movingFloors;
    void updateMovingFloors();
    bool inversed = false;

private:
    QSoundEffect* m_soundBrick = nullptr;
    bool soundBrickPlayed = false;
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
    Sprite* pBoss = nullptr;
    Sprite* m_pLevelNumber = nullptr;
    Sprite* m_pLevelNumberAcutal = nullptr;
};

#endif // PATHOFPAIN_LEVEL_H





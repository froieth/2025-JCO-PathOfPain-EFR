//
// Created by froieth on 04.12.2025.
//


#ifndef PATHOFPAIN_LEVEL_H
#define PATHOFPAIN_LEVEL_H

#include "gamescene.h"
#include "obstacle.h"
#include "sprite.h"
#include "FinishPoint.h"
#include "trigger.h"

class level {
public:
    void load(GameScene* scene, Sprite* pPersonnage, int level);
    void animationEnd(GameScene* scene);
    void clear(GameScene* scene);
    QList<Sprite*> getPiques();
    QList<Trigger*> getTriggers();
    Sprite* getFinishDoor() {
        return pFinishDoor;
    }
    int nombreLevel = 3;

private:
    obstacle* pObstacle = new obstacle();
    QList<Sprite*> m_piques;
    QList<Trigger*> m_triggers;
    FinishPoint *pFinishPoint = new FinishPoint();
    Sprite* pFinishDoor = nullptr;

    Sprite* m_pSol = nullptr;
    Sprite* m_pPlafond = nullptr;
    Sprite* m_pMurDroite = nullptr;
    Sprite* m_pMurGauche = nullptr;
    Sprite* m_pLevelNumber = nullptr;
    Sprite* m_pLevelNumberAcutal = nullptr;
};

#endif // PATHOFPAIN_LEVEL_H





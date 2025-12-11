//
// Created by froieth on 04.12.2025.
//


#ifndef PATHOFPAIN_LEVEL_H
#define PATHOFPAIN_LEVEL_H

#include "gamescene.h"
#include "obstacle.h"
#include "sprite.h"
#include "FinishPoint.h"


class level {
public:
    void load(GameScene* scene, Sprite* pPersonnage, int level);
    void animationEnd(GameScene* scene);
    QList<Sprite*> getPiques() {
        return m_piques;
    };

    Sprite* getFinishDoor() {
        return pFinishDoor;
    }
private:
    obstacle* pObstacle = new obstacle();
    QList<Sprite*> m_piques;
    FinishPoint *pFinishPoint = new FinishPoint();
    Sprite* pFinishDoor = pFinishPoint->getFinishPoint();
};

#endif // PATHOFPAIN_LEVEL_H





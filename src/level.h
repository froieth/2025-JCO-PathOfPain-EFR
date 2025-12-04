//
// Created by froieth on 04.12.2025.
//


#ifndef PATHOFPAIN_LEVEL_H
#define PATHOFPAIN_LEVEL_H

#include "gamescene.h"
#include "obstacle.h"
#include "sprite.h"


class level {
public:
    void load(GameScene* scene, Sprite* pPersonnage, int level);
    QList<Sprite*> getPiques() {
        return m_piques;
    };
private:
    obstacle* pObstacle = new obstacle();
    QList<Sprite*> m_piques;
};

#endif // PATHOFPAIN_LEVEL_H





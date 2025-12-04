//
// Created by froieth on 04.12.2025.
//


#ifndef PATHOFPAIN_LEVEL_H
#define PATHOFPAIN_LEVEL_H

#include "gamescene.h"
#include "sprite.h"

class level {
public:
    void loadLevel1(GameScene* scene);

private:
    level* m_currentLevel = nullptr;
};




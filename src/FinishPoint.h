//
// Created by froieth on 11.12.2025.
//

#ifndef PATHOFPAIN_FINISHPOINT_H
#define PATHOFPAIN_FINISHPOINT_H
#include "sprite.h"


class FinishPoint {
public:
    Sprite* getFinishPoint();
    void changeAnimation(Sprite* s);
};


#endif //PATHOFPAIN_FINISHPOINT_H
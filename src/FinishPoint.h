/**
  Déclaration de la classe finishpoint.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#ifndef PATHOFPAIN_FINISHPOINT_H
#define PATHOFPAIN_FINISHPOINT_H
#include "sprite.h"


class FinishPoint {
public:
    Sprite* getFinishPoint();
    void changeFinishPointAnimation(Sprite* s);
    Sprite* getFinishKey();
};


#endif //PATHOFPAIN_FINISHPOINT_H
/**
  Déclaration de la classe obstacle.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#ifndef PATHOFPAIN_OBSTACLE_H
#define PATHOFPAIN_OBSTACLE_H
#include "sprite.h"


class obstacle {
public:

    Sprite* getPique();
    Sprite* getFlamme();
    Sprite* getLaser();
    Sprite* getLaserNonStop();
private:

};


#endif //PATHOFPAIN_OBSTACLE_H
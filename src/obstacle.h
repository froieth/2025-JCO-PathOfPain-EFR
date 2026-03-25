/**
  \file
  \brief    Déclaration de la classe obstacle.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#ifndef PATHOFPAIN_OBSTACLE_H
#define PATHOFPAIN_OBSTACLE_H
#include "sprite.h"

/**
 * @brief Classe permettant de gérer des obstacle
 */
class obstacle {
public:
    Sprite* getPique();
    Sprite* getFlamme();
    Sprite* getLaser();
    Sprite* getLaserNonStop();
private:

};


#endif //PATHOFPAIN_OBSTACLE_H
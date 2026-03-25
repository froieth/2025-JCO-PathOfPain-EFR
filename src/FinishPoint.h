/**
  \file
  \brief    Déclaration de la classe finishpoint.
  \author   Ethan Froidevaux
  \date     mars 2026
*/



#ifndef PATHOFPAIN_FINISHPOINT_H
#define PATHOFPAIN_FINISHPOINT_H
#include "sprite.h"

/**
 * @brief Classe qui permet de gérer les objets permettant de finir le niveau
 */
class FinishPoint {
public:
    Sprite* getFinishPoint();
    void changeFinishPointAnimation(Sprite* pFinishPoint);
    Sprite* getFinishKey();
};


#endif //PATHOFPAIN_FINISHPOINT_H
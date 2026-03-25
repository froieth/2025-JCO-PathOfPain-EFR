/**
  \file
  \brief    Définition de la classe finishpoint.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#include "FinishPoint.h"
#include "resources.h"

/**
 * @brief Permet d'obtenir la porte de sortie
 * @return un sprite de la porte de sortie
 */
Sprite* FinishPoint::getFinishPoint() {
    Sprite* pFinishPoint = new Sprite(GameFramework::imagesPath() + "pathOfPain/finishPoint/Door.png");
    pFinishPoint->setScale(1.3);
    return pFinishPoint;
}

/**
 * @brief Change l'image de la porte de sortie fournit en paramètre par l'animation de fin de cette dernière
 * @param pFinishPoint Sprite de la porte de sortie
 */
void FinishPoint::changeFinishPointAnimation(Sprite* pFinishPoint) {
    pFinishPoint->clearAnimationFrames();
    pFinishPoint->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/Door.png");
    pFinishPoint->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_1.png");
    pFinishPoint->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_2.png");
    pFinishPoint->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_3.png");
    pFinishPoint->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_4.png");
    pFinishPoint->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_5.png");
    pFinishPoint->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_6.png");
    pFinishPoint->setScale(1.3);
    pFinishPoint->startAnimationOnce(100);
    pFinishPoint->setEmitSignalEndOfAnimationEnabled(true);
}

/**
 * @brief Permet d'obtenir la clé de sortie
 * @return un sprite de la clé de sortie
 */
Sprite* FinishPoint::getFinishKey() {
    Sprite *pFinishKey = new Sprite(GameFramework::imagesPath() + "pathOfPain/finishPoint/key/key_1.png");
    for (int imageNumber = 2; imageNumber <= 12; imageNumber++) {
        pFinishKey->addAnimationFrame(GameFramework::imagesPath() +
                                  QString("pathOfPain/finishPoint/key/key_%1.png").arg(imageNumber));
    }
    pFinishKey->setScale(3);
    pFinishKey->startAnimation(100);
    return pFinishKey;
}


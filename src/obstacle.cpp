/**
  \file
  \brief    Dénfinition de la classe obstacle.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#include "obstacle.h"
#include "sprite.h"
#include "GameScene.h"
#include "resources.h"

/**
 * @brief Permet d'obtenir un pique
 * @return le sprite d'un pique
 */
Sprite *obstacle::getPique() {
    // Créer un pique
    Sprite *pPique = new Sprite(GameFramework::imagesPath() + "pathOfPain/trap/pique/pique_1.png");
    for (int imageNumber = 2; imageNumber <= 8; imageNumber++) {
        pPique->addAnimationFrame(GameFramework::imagesPath() +
                                  QString("pathOfPain/trap/pique/pique_%1.png").arg(imageNumber));
    }
    pPique->setScale(1);
    pPique->startAnimation(100);
    return pPique;
}

/**
 * @brief Permet d'obtenir une flamme
 * @return le sprite d'une flamme
 */
Sprite *obstacle::getFlamme() {
    // Créer une flamme
    Sprite *pFlamme = new Sprite(GameFramework::imagesPath() + "pathOfPain/trap/flamme/flamme_1.png");
    for (int imageNumber = 2; imageNumber <= 9; imageNumber++) {
        pFlamme->addAnimationFrame(GameFramework::imagesPath() +
                                   QString("pathOfPain/trap/flamme/flamme_%1.png").arg(imageNumber));
    }
    pFlamme->setScale(2);
    pFlamme->startAnimation(100);
    return pFlamme;
}

/**
 * @brief Permet d'obtenir un laser
 * @return le sprite d'un laser
 */
Sprite *obstacle::getLaser() {
    // Créer un laser
    Sprite *pLaser = new Sprite(GameFramework::imagesPath() + "");
    for (int imageNumber = 1; imageNumber <= 8; imageNumber++) {
        pLaser->addAnimationFrame(GameFramework::imagesPath() +
                                    QString("pathOfPain/trap/laser/laser_%1.png").arg(imageNumber));
    }
    pLaser->startAnimation(75);
    return pLaser;
}

/**
 * @brief Permet d'obtenir un laser qui ne s'arrete pas
 * @return le sprite d'un laser
 */
Sprite *obstacle::getLaserNonStop() {
    // Créer un laser
    Sprite *pLaser = new Sprite(GameFramework::imagesPath() + "pathOfPain/trap/laser/nonStop/laser_1");
    for (int imageNumber = 2; imageNumber <= 4; imageNumber++) {
        pLaser->addAnimationFrame(GameFramework::imagesPath() +
                                    QString("pathOfPain/trap/laser/nonStop/laser_%1").arg(imageNumber));
    }
    pLaser->startAnimation(110);
    return pLaser;
}

/**
  Dénfinition de la classe obstacle.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#include "obstacle.h"
#include "sprite.h"
#include "GameScene.h"
#include "resources.h"

//! @return un pique animé
Sprite* obstacle::getPique() {
    // Initialisation d'un pique
    Sprite* pPique = new Sprite(GameFramework::imagesPath() + "pathOfPain/trap/pique/pique_1.png");
    for (int imageNumber = 2; imageNumber <= 8; imageNumber++) {
        pPique->addAnimationFrame(GameFramework::imagesPath() +
        QString("pathOfPain/trap/pique/pique_%1.png").arg(imageNumber));
    }
    pPique->setScale(1);
    pPique->startAnimation(100);
    return pPique;
}

//! @return une flamme
Sprite* obstacle::getFlamme() {
    // Animation d'une flamme
    Sprite* pFlamme = new Sprite(GameFramework::imagesPath() + "pathOfPain/trap/flamme/flamme_1.png");
    for (int imageNumber = 2; imageNumber <= 9; imageNumber++) {
        pFlamme->addAnimationFrame(GameFramework::imagesPath() +
        QString("pathOfPain/trap/flamme/flamme_%1.png").arg(imageNumber));
    }
    pFlamme->setScale(2);
    pFlamme->startAnimation(100);
    return pFlamme;
}
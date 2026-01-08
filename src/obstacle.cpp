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
    Sprite* pPique = new Sprite(GameFramework::imagesPath() + "pathOfPain/pique/pique_1.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_2.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_3.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_4.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_5.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_6.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_7.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_8.png");
    pPique->setScale(1);
    pPique->startAnimation(100);
    return pPique;
}
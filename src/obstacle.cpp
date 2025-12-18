//
// Created by froieth on 04.12.2025.
//

#include "obstacle.h"
#include "sprite.h"
#include "GameScene.h"

Sprite* obstacle::getPique() {
    Sprite* pPique = new Sprite(GameFramework::imagesPath() + "pathOfPain/pique/pique_1.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_2.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_3.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_4.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_5.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_6.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_7.png");
    pPique->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/pique/pique_8.png");
    pPique->setScale(0.7);
    pPique->startAnimation(100);
    return pPique;
}
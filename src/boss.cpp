//
// Created by froieth on 26.02.2026.
//

#include "boss.h"

#include "resources.h"



Sprite* boss::getBoss() {
    Sprite* pBoss = new Sprite(GameFramework::imagesPath() + "pathOfPain/boss/attaque/Alien-Attaque_1.png");
    for (int imageNumber = 2; imageNumber <= 8; imageNumber++) {
        pBoss->addAnimationFrame(GameFramework::imagesPath() +
                                  QString("pathOfPain/boss/attaque/Alien-Attaque_%1.png").arg(imageNumber));
    }
    pBoss->setScale(5);
    pBoss->startAnimation(100);
    return pBoss;
}

//
// Created by froieth on 11.12.2025.
//

#include "FinishPoint.h"
#include "resources.h"


Sprite* FinishPoint::getFinishPoint() {
    Sprite* pFinishPoint = new Sprite(GameFramework::imagesPath() + "pathOfPain/finishPoint/Door.png");
    pFinishPoint->setScale(1.3);
    return pFinishPoint;
}

void FinishPoint::changeAnimation(Sprite* s) {
    s->clearAnimationFrames();
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_1.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_2.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_3.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_4.png");
    s->setScale(1.3);
    s->startAnimationOnce(100);
    s->setEmitSignalEndOfAnimationEnabled(true);
    {
        // TODO : faire pour que quand l'animation est fini ce soit la dernière frame qui soit affiché
        //s->clearAnimationFrames();
        //s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_4.png");
        //s->startAnimationOnce(100);
    }
}



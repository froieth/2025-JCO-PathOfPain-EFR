/**
  Définition de la classe finishpoint.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#include "FinishPoint.h"
#include "resources.h"


Sprite* FinishPoint::getFinishPoint() {
    Sprite* pFinishPoint = new Sprite(GameFramework::imagesPath() + "pathOfPain/finishPoint/Door.png");
    pFinishPoint->setScale(1.3);
    return pFinishPoint;
}

void FinishPoint::changeFinishPointAnimation(Sprite* s) {
    s->clearAnimationFrames();
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/Door.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_1.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_2.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_3.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_4.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_5.png");
    s->addAnimationFrame(GameFramework::imagesPath() + "pathOfPain/finishPoint/DoorAnimation_Finish_6.png");
    s->setScale(1.3);
    s->startAnimationOnce(100);
    s->setEmitSignalEndOfAnimationEnabled(true);
}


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


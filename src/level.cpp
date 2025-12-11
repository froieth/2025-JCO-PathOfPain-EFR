#include "level.h"
#include "gamecore.h"


const int EPAISSEUR_MUR = 100;
const Qt::GlobalColor COULEUR_MUR = Qt::white;

void level::load(GameScene* scene, Sprite* pPersonnage, int level) {
    // ------------------------------
    // MONDE DE BASE
    // ------------------------------
    QPixmap pixmapSol(scene->width(), EPAISSEUR_MUR);
    QPixmap pixmapMur(EPAISSEUR_MUR, scene->height());
    pixmapSol.fill(COULEUR_MUR);
    pixmapMur.fill(COULEUR_MUR);

    Sprite* pSol = new Sprite(pixmapSol);
    scene->addSpriteToScene(pSol);
    pSol->setPos(0, scene->height() - EPAISSEUR_MUR);

    Sprite* pPlafond = new Sprite(pixmapSol);
    scene->addSpriteToScene(pPlafond);
    pPlafond->setPos(0, 0);

    Sprite* pMurDroite = new Sprite(pixmapMur);
    scene->addSpriteToScene(pMurDroite);
    pMurDroite->setPos(scene->width() - EPAISSEUR_MUR, 0);

    Sprite* pMurGauche = new Sprite(pixmapMur);
    scene->addSpriteToScene(pMurGauche);
    pMurGauche->setPos(0, 0);



    switch(level) {
        case 1: pPersonnage->setPos(150, scene->height() - EPAISSEUR_MUR - 25);
            for (int i = 0; i < 3; i++) {
                Sprite* pPique = pObstacle->getPique();
                pPique->setPos(600+44*i,600-24);
                scene->addSpriteToScene(pPique);
                m_piques.append(pPique);
            }
            pFinishDoor->setPos(900,600-14.5);
            scene->addSpriteToScene(pFinishDoor);
            break;
    }
}

void level::animationEnd(GameScene* scene) {
    pFinishPoint->changeAnimation(pFinishDoor);
}
#include "level.h"
#include "gamecore.h"


const int EPAISSEUR_MUR = 100;
const Qt::GlobalColor COULEUR_MUR = Qt::white;

void level::load(GameScene* scene, Sprite* pPersonnage, int levelNum) {
    // ------------------------------
    // MONDE DE BASE
    // ------------------------------
    QPixmap pixmapSol(scene->width(), EPAISSEUR_MUR);
    QPixmap pixmapMur(EPAISSEUR_MUR, scene->height());
    pixmapSol.fill(COULEUR_MUR);
    pixmapMur.fill(COULEUR_MUR);

    m_pSol = new Sprite(pixmapSol);
    scene->addSpriteToScene(m_pSol);
    m_pSol->setPos(0, scene->height() - EPAISSEUR_MUR);

    m_pPlafond = new Sprite(pixmapSol);
    scene->addSpriteToScene(m_pPlafond);
    m_pPlafond->setPos(0, 0);

    m_pMurDroite = new Sprite(pixmapMur);
    scene->addSpriteToScene(m_pMurDroite);
    m_pMurDroite->setPos(scene->width() - EPAISSEUR_MUR, 0);

    m_pMurGauche = new Sprite(pixmapMur);
    scene->addSpriteToScene(m_pMurGauche);
    m_pMurGauche->setPos(0, 0);

    switch(levelNum) {
        case 1:
            pPersonnage->setPos(150, scene->height() - EPAISSEUR_MUR - 25);

            for (int i = 0; i < 3; i++) {
                Sprite* pPique = pObstacle->getPique();
                pPique->setPos(600+31*i, 600-10.5);
                scene->addSpriteToScene(pPique);
                m_piques.append(pPique);
            }



            for (int i = 0; i < 2; i++) {
                m_triggers.append(new Trigger(
                    QRectF(1130 + i*100, 600 + i*-50, 50, 50),
                    SPAWN_ENEMIES,
                    [this, scene, i]() {
                        Sprite* pPique = pObstacle->getPique();
                        pPique->setPos(1160 + i*85, 600-10.5);
                        scene->addSpriteToScene(pPique);
                        m_piques.append(pPique);
                    },
                    true
                ));
            }


            // RECRÉER la porte à chaque load
            pFinishDoor = pFinishPoint->getFinishPoint();
            pFinishDoor->setPos(1200, 600-23);
            scene->addSpriteToScene(pFinishDoor);
            break;

        case 2:
            pPersonnage->setPos(150, scene->height() - EPAISSEUR_MUR - 25);

            for (int i = 0; i < 3; i++) {
                Sprite* pPique = pObstacle->getPique();
                pPique->setPos(600+31*i, 600-10.5);
                scene->addSpriteToScene(pPique);
                m_piques.append(pPique);
            }

            // RECRÉER la porte à chaque load
            pFinishDoor = pFinishPoint->getFinishPoint();
            pFinishDoor->setPos(900, 600-23);
            scene->addSpriteToScene(pFinishDoor);
            break;
    }
}

void level::animationEnd(GameScene* scene) {
    pFinishPoint->changeAnimation(pFinishDoor);
}


void level::clear(GameScene* scene) {
    // Supprimer tous les piques
    for (Sprite* pique : m_piques) {
        if (pique) {
            scene->removeSpriteFromScene(pique);
            delete pique;
        }
    }
    m_piques.clear();

    // Nettoyer les anciens triggers
    m_triggers.clear();

    // Supprimer la porte de fin
    if (pFinishDoor) {
        scene->removeSpriteFromScene(pFinishDoor);
        delete pFinishDoor;
        pFinishDoor = nullptr;  // Important: remettre à nullptr
    }

    // Supprimer le sol
    if (m_pSol) {
        scene->removeSpriteFromScene(m_pSol);
        delete m_pSol;
        m_pSol = nullptr;
    }

    // Supprimer le plafond
    if (m_pPlafond) {
        scene->removeSpriteFromScene(m_pPlafond);
        delete m_pPlafond;
        m_pPlafond = nullptr;
    }

    // Supprimer le mur droit
    if (m_pMurDroite) {
        scene->removeSpriteFromScene(m_pMurDroite);
        delete m_pMurDroite;
        m_pMurDroite = nullptr;
    }

    // Supprimer le mur gauche
    if (m_pMurGauche) {
        scene->removeSpriteFromScene(m_pMurGauche);
        delete m_pMurGauche;
        m_pMurGauche = nullptr;
    }
}

QList<Sprite*> level::getPiques() {
    return m_piques;
}

QList<Trigger*> level::getTriggers() {
    return m_triggers;
}

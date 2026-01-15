/**
  Définition de la classe level.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#include "level.h"
#include "gamecore.h"
#include "resources.h"
#include "levelloader.h"


const int EPAISSEUR_MUR = 100;
const int EPAISSEUR_SOL = 320;
const int HAUTEUR_LVL_1 = 459;
const Qt::GlobalColor COULEUR_MUR = Qt::white;

void level::load(GameScene *scene, Sprite *pPersonnage, int levelNum) {
    // ------------------------------
    // MONDE DE BASE
    // ------------------------------
    /*
    QPixmap pixmapSol(scene->width(), EPAISSEUR_SOL);
    QPixmap pixmapMur(EPAISSEUR_MUR, scene->height());
    pixmapSol.fill(COULEUR_MUR);
    pixmapMur.fill(COULEUR_MUR);

    m_pSol = new Sprite(pixmapSol);
    scene->addSpriteToScene(m_pSol);
    m_pSol->setPos(0, scene->height() - 230);

    m_pPlafond = new Sprite(pixmapSol);
    scene->addSpriteToScene(m_pPlafond);
    m_pPlafond->setPos(0, 0);

    m_pMurDroite = new Sprite(pixmapMur);
    scene->addSpriteToScene(m_pMurDroite);
    m_pMurDroite->setPos(scene->width() - EPAISSEUR_MUR, 0);

    m_pMurGauche = new Sprite(pixmapMur);
    scene->addSpriteToScene(m_pMurGauche);
    m_pMurGauche->setPos(0, 0);
*/

    for (int i = 0; i < 15; i++) {
        // Ajout du sol
        Sprite *sol = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/mur/sol.png");
        sol->setScale(3.0);
        sol->setPos(96 * i, scene->height() - 310);
        scene->addSpriteToScene(sol);
        m_murs.append(sol);

        // Ajout du plafond
        Sprite *plafond = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/mur/plafond.png");
        plafond->setScale(3.0);
        plafond->setPos(96 * i, 0);
        scene->addSpriteToScene(plafond);
        m_murs.append(plafond);
    }

    for (int i = 0; i < 1; i++) {
        // Ajout du mur de gauche
        Sprite *murDroit = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/mur/mur.png");
        murDroit->setScale(4.1);
        murDroit->setPos(0, 295);
        scene->addSpriteToScene(murDroit);
        m_murs.append(murDroit);

        // Ajout du mur de droite
        Sprite *murGauche = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/mur/mur.png");
        murGauche->setScale(4.1);
        murGauche->setPos(scene->width() - 193, 295);
        scene->addSpriteToScene(murGauche);
        m_murs.append(murGauche);
    }

    // Affichage du level actuel
    m_pLevelNumber = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/levelNumber/Autre.png");
    m_pLevelNumberAcutal = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/levelNumber/Actuel.png");
    // Calcule où l'affichage du level doit être affiché
    for (int i = 0; i < nombreLevel; i++) {
        QPointF level_number_pos(scene->width() / 2 + (i - (nombreLevel - 1) / 2.0) * 50, 200);
        if (levelNum == i + 1) {
            scene->addSpriteToScene(m_pLevelNumberAcutal);
            m_pLevelNumberAcutal->setPos(level_number_pos);
        } else {
            Sprite *pLevelNumber = new Sprite(
                GameFramework::imagesPath() + "pathOfPain/interface/levelNumber/Autre.png");
            pLevelNumber->setPos(level_number_pos);
            scene->addSpriteToScene(pLevelNumber);
        }
    }

    // Charge le level actuel depuis son fichier texte
    LevelData levelData = LevelLoader::loadLevel(levelNum);

    // Position du joueur
    {
        pPersonnage->setPos(levelData.playerStart);
    }

    // Créer la porte de fin
    pFinishDoor = pFinishPoint->getFinishPoint();
    pFinishDoor->setPos(levelData.finishDoor);
    if (pFinishDoor->top() == 0 && pFinishDoor->left() == 0) {
        pFinishDoor->destroyed();
    } else {
        scene->addSpriteToScene(pFinishDoor);
    }

    // Créer les triggers
    for (const LevelData::TriggerData &triggerData: levelData.triggers) {
        if (triggerData.type == "SPAWN_SPIKE") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, scene, triggerData]() {
                    Sprite *pPique = pObstacle->getPique();
                    pPique->setPos(triggerData.spikeSpawnPos);
                    scene->addSpriteToScene(pPique);
                    m_traps.append(pPique);
                },
                true
            ));
        } else if (triggerData.type == "MOVE_DOOR") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, scene, triggerData]() {
                    // Faire disparaître la porte actuelle
                    if (pFinishDoor) {
                        scene->removeSpriteFromScene(pFinishDoor);

                        // Déplacer la porte
                        pFinishDoor->setPos(triggerData.newDoorPos);
                        pFinishDoor->show();
                        scene->addSpriteToScene(pFinishDoor);
                    }
                },
                true // Usage unique
            ));
        } else if (triggerData.type == "SPAWN_LASER") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, scene, triggerData]() {
                    Sprite *pLaser = nullptr;
                    if (triggerData.nonStop == 1) { pLaser = pObstacle->getLaserNonStop(); } else {
                        pLaser = pObstacle->getLaser();
                    }
                    pLaser->setPos(triggerData.laserSpawnPos);
                    scene->addSpriteToScene(pLaser);
                    m_traps.append(pLaser);
                },
                true // Usage unique
            ));
        } else if (triggerData.type == "SPAWN_TRIGGER_LASER") {
            // Trigger qui crée un autre trigger pour spawner un laser
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, scene, triggerData]() {
                    // Créer un nouveau trigger qui spawnera le laser
                    Trigger *newTrigger = new Trigger(
                        triggerData.triggerZone,
                        SPAWN_ENEMIES,
                        [this, scene, triggerData]() {
                            Sprite *pLaser = nullptr;
                            if (triggerData.triggerLaserNonStop == 1) {
                                pLaser = pObstacle->getLaserNonStop();
                            } else {
                                pLaser = pObstacle->getLaser();
                            }
                            pLaser->setPos(triggerData.triggerLaserPos);
                            scene->addSpriteToScene(pLaser);
                            m_traps.append(pLaser);
                        },
                        true // Usage unique
                    );
                    m_triggers.append(newTrigger);
                },
                true // Usage unique
            ));
        }
    }

    // TODO : Supprimer les plateforme dans le clear et les mettre dans une liste
    // Créer les plateforme
    for (const QPointF &platformPos: levelData.platforms) {
        Sprite *pPlateforme = new Sprite(GameFramework::imagesPath() + "pathOfPain/plateforme/plateforme.png");
        pPlateforme->setScale(3);
        pPlateforme->setPos(platformPos);
        scene->addSpriteToScene(pPlateforme);
        m_platforms.append(pPlateforme);
    }


    // Créer les piques
    for (const QPointF &spikePos: levelData.spikes) {
        Sprite *pPique = pObstacle->getPique();
        pPique->setPos(spikePos);
        scene->addSpriteToScene(pPique);
        m_traps.append(pPique);
    }

    // Créer les flammes
    for (const QPointF &firePos: levelData.fire) {
        Sprite *pFlamme = pObstacle->getFlamme();
        pFlamme->setPos(firePos);
        scene->addSpriteToScene(pFlamme);
        m_traps.append(pFlamme);
        m_flammes.append(pFlamme);
    }

    for (const QPointF &eclairePos: levelData.laser) {
        Sprite *pEclaire = pObstacle->getLaser();
        pEclaire->setPos(eclairePos);
        scene->addSpriteToScene(pEclaire);
        m_traps.append(pEclaire);
    }

    for (const QPointF &eclaireNonStopPos: levelData.laserNonStop) {
        Sprite *pEclaire = pObstacle->getLaserNonStop();
        pEclaire->setPos(eclaireNonStopPos);
        scene->addSpriteToScene(pEclaire);
        m_traps.append(pEclaire);
    }

    switch (levelNum) {
        case 2:
            deleteTraps(scene);
            int i = 0;
            // Créer les piques
            for (const QPointF &spikePos: levelData.spikes) {
                Sprite *pPique = pObstacle->getPique();
                if (i == 1) {
                    QTransform t;
                    t.scale(-1.f, 1.f); // flip horizontal
                    pPique->setTransform(t); // Retourne horizontalement
                }
                pPique->setPos(spikePos);
                scene->addSpriteToScene(pPique);
                m_traps.append(pPique);
                i++;
            }
            break;
    }
}

//! Change l'animation de la porte
//! @param scene La scene principale
void level::animationEnd(GameScene *scene) {
    pFinishPoint->changeAnimation(pFinishDoor);
}

//! Supprime tout les éléments du level
//! @param scene La scene principale
void level::clear(GameScene *scene) {
    // Supprimer tous les piques
    deleteTraps(scene);

    // Supprime les murs
    for (Sprite *mur: m_murs) {
        if (mur) {
            scene->removeSpriteFromScene(mur);
            delete mur;
        }
    }
    m_murs.clear();

    // Supprime les plateformes
    for (Sprite *platform: m_platforms) {
        if (platform) {
            scene->removeSpriteFromScene(platform);
            delete platform;
        }
    }
    m_platforms.clear();

    // Nettoyer les anciens triggers
    m_triggers.clear();

    // Supprimer la porte de fin
    if (pFinishDoor) {
        scene->removeSpriteFromScene(pFinishDoor);
        delete pFinishDoor;
        pFinishDoor = nullptr;
    }
}

void level::deleteTraps(GameScene *scene) {
    // Supprimer tous les piques
    for (Sprite *trap: m_traps) {
        if (trap) {
            scene->removeSpriteFromScene(trap);
            delete trap;
        }
    }
    m_traps.clear();
}

//! Cette fonction permet de détecter les piques dans gamecore
//! @return la liste des piques ajouter au level
QList<Sprite *> level::getTraps() {
    return m_traps;
}

//! Cette fonction permet de détecter les trigger dans gamecore
//! @return la liste des trigger ajouter au level
QList<Trigger *> level::getTriggers() {
    return m_triggers;
}

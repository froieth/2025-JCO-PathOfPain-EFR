/**
  \file
  \brief    Définition de la classe level.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#include "level.h"

#include "boss.h"
#include "gamecore.h"
#include "resources.h"
#include "levelloader.h"

/**
 * @brief Créer les niveaux
 * @param scene Scene de base
 * @param pPersonnage Personnage
 * @param levelNum Numéro du niveau à créer
 * @param nbreLevel Nombre de niveau total
 */
void level::load(GameScene *scene, Sprite *pPersonnage, int levelNum, int nbreLevel) {
    m_cleared = false;

    // Son de brick
    m_soundBrick = new QSoundEffect();
    m_soundBrick->setSource(QUrl::fromLocalFile(
        GameFramework::soundsPath() + "pathOfPain/brick.wav"
    ));
    m_soundBrick->setVolume(0.3f);

    // Monde de base
    for (int i = 0; i < 15; i++) {
        // Ajout du sol
        Sprite *sol = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/mur/sol.png");
        sol->setScale(3.0);
        sol->setPos(96 * i, scene->height() - 370);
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
        murGauche->setPos(scene->width() - 189, 295);
        scene->addSpriteToScene(murGauche);
        m_murs.append(murGauche);
    }

    // Affichage du level actuel
    if (levelNum != 999) {
        m_pLevelNumberAcutal = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/levelNumber/Actuel.png");
        // Calcule où l'affichage du level doit être affiché
        for (int i = 0; i < nbreLevel; i++) {
            QPointF level_number_pos(scene->width() / 2 + (i - (nbreLevel - 1) / 2.0) * 50, 200);
            if (levelNum == i + 1) {
                scene->addSpriteToScene(m_pLevelNumberAcutal);
                m_pLevelNumberAcutal->setPos(level_number_pos);
                m_level_affichage.append(m_pLevelNumberAcutal);
            } else {
                Sprite *pLevelNumber = new Sprite(
                    GameFramework::imagesPath() + "pathOfPain/interface/levelNumber/Autre.png");
                pLevelNumber->setPos(level_number_pos);
                scene->addSpriteToScene(pLevelNumber);
                m_level_affichage.append(pLevelNumber);
            }
        }
    }

    // Corrige le bug pour les grands écrans
    for (int i = 15; i < 16; i++) {
        // Ajout du sol
        Sprite *sol = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/mur/sol.png");
        sol->setScale(3.0);
        sol->setPos(96 * i, scene->height() - 370);
        scene->addSpriteToScene(sol);
        m_murs.append(sol);

        // Ajout du plafond
        Sprite *plafond = new Sprite(GameFramework::imagesPath() + "pathOfPain/interface/mur/plafond.png");
        plafond->setScale(3.0);
        plafond->setPos(96 * i, 0);
        scene->addSpriteToScene(plafond);
        m_murs.append(plafond);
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

    // Créer la clé de sortie
    if (!pFinishKey) {
        pFinishKey = pFinishPoint->getFinishKey();
        pFinishKey->setPos(levelData.finishKey);

        if (pFinishKey->top() == 0 && pFinishKey->left() == 0) {
            pFinishKey->destroyed();
        } else {
            scene->addSpriteToScene(pFinishKey);
        }
    }

    // Créer les boss
    int index = 0;
    for (const LevelData::BossData &bossData : levelData.bosses) {
        Sprite *pBoss = cBoss->getBoss(bossData.scale);
        pBoss->setPos(bossData.pos);

        if (bossData.pos == QPointF(0, 0)) {
            pBoss->destroyed();
        } else {
            scene->addSpriteToScene(pBoss);
        }

        if (index % 2 != 0) {
            QTransform t;
            t.scale(-1.f, 1.f);
            pBoss->setTransform(t);
        }
        m_bosses.append(pBoss);
        index++;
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
                true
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
                true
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
                        true
                    );
                    m_triggers.append(newTrigger);
                },
                true
            ));
        } else if (triggerData.type == "MOVE_FLOOR") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, triggerData]() {
                    // Vérifier que l'index est valide
                    if (triggerData.floorIndex >= 0 && triggerData.floorIndex < m_murs.size()) {
                        MovingFloor movingFloor;
                        movingFloor.floor = m_murs[triggerData.floorIndex];
                        movingFloor.targetPos = triggerData.floorTargetPos;
                        movingFloor.speed = triggerData.floorSpeed;
                        movingFloor.isMoving = true;

                        m_movingFloors.append(movingFloor);
                    }
                },
                true
            ));
        } else if (triggerData.type == "INVERSED") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this]() {
                    inversed = !inversed;
                },
                true
            ));
        } else if (triggerData.type == "DELAYED_MOVE_FLOOR") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, triggerData]() {

                    QTimer *t = new QTimer(this);
                    t->setSingleShot(true);
                    t->setInterval(triggerData.delayMs);
                    m_activeTimers.append(t);
                    connect(t, &QTimer::timeout, this, [this, triggerData, t]() {
                        m_activeTimers.removeOne(t);
                        t->deleteLater();
                        if (m_cleared) return;
                        if (triggerData.floorIndex >= 0 && triggerData.floorIndex < m_murs.size()) {
                            MovingFloor mf;
                            mf.floor      = m_murs[triggerData.floorIndex];
                            mf.targetPos  = triggerData.floorTargetPos;
                            mf.speed      = triggerData.floorSpeed;
                            mf.isMoving   = true;
                            m_movingFloors.append(mf);
                        }
                    });
                    t->start();
                },
                true
            ));

        } else if (triggerData.type == "DELAYED_MOVE_PLATFORME") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, triggerData]() {

                    QTimer *t = new QTimer(this);
                    t->setSingleShot(true);
                    t->setInterval(triggerData.delayMs);
                    m_activeTimers.append(t);
                    connect(t, &QTimer::timeout, this, [this, triggerData, t]() {
                        m_activeTimers.removeOne(t);
                        t->deleteLater();
                        if (m_cleared) return;
                        if (triggerData.platformIndex >= 0 && triggerData.platformIndex < m_platforms.size()) {
                            MovingPlatform mp;
                            mp.platform      = m_platforms[triggerData.platformIndex];
                            mp.targetPos  = triggerData.platformTargetPos;
                            mp.speed      = triggerData.platformSpeed;
                            mp.isMoving   = true;
                            m_movingPlatforms.append(mp);
                        }
                    });
                    t->start();
                },
                true
            ));

        } else if (triggerData.type == "DELAYED_MOVE_BOSS") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, triggerData]() {
                    QTimer *t = new QTimer(this);
                    t->setSingleShot(true);
                    t->setInterval(triggerData.delayMs);
                    m_activeTimers.append(t);
                    connect(t, &QTimer::timeout, this, [this, triggerData, t]() {
                        m_activeTimers.removeOne(t);
                        t->deleteLater();
                        if (m_cleared) return;
                        if (triggerData.bossIndex >= 0 && triggerData.bossIndex < m_bosses.size()) {
                            MovingBoss mb;
                            mb.boss      = m_bosses[triggerData.bossIndex];
                            mb.targetPos = triggerData.bossTargetPos;
                            mb.speed     = triggerData.bossSpeed;
                            mb.isMoving  = true;
                            m_movingBosses.append(mb);
                        }
                    });
                    t->start();
                },
                true
            ));
        } else if (triggerData.type == "DELAYED_FLIP_BOSS") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, triggerData]() {
                    QTimer *t = new QTimer(this);
                    t->setSingleShot(true);
                    t->setInterval(triggerData.delayMs);
                    m_activeTimers.append(t);
                    connect(t, &QTimer::timeout, this, [this, triggerData, t]() {
                        m_activeTimers.removeOne(t);
                        t->deleteLater();
                        if (m_cleared) return;
                        if (triggerData.bossIndex < 0 || triggerData.bossIndex >= m_bosses.size())
                            return;

                        Sprite *pBoss = m_bosses[triggerData.bossIndex];
                        QTransform current = pBoss->transform();
                        QTransform flipped;
                        flipped.scale(-current.m11(), current.m22());
                        pBoss->setTransform(flipped);
                    });
                    t->start();
                },
                true
            ));
        } else if (triggerData.type == "DELAYED_CHANGE_BOSS_ANIM") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, triggerData]() {
                    QTimer *t = new QTimer(this);
                    t->setSingleShot(true);
                    t->setInterval(triggerData.delayMs);
                    m_activeTimers.append(t);
                    connect(t, &QTimer::timeout, this, [this, triggerData, t]() {
                        m_activeTimers.removeOne(t);
                        t->deleteLater();
                        if (m_cleared) return;
                        if (triggerData.bossIndex < 0 || triggerData.bossIndex >= m_bosses.size())
                            return;

                        boss::BossAnimation anim = boss::IDLE;
                        if (triggerData.bossAnimationType == "DANCE")  anim = boss::DANCE;
                        else if (triggerData.bossAnimationType == "ATTACK") anim = boss::ATTACK;
                        else if (triggerData.bossAnimationType == "WALK")   anim = boss::WALK;

                        cBoss->changeBossAnimation(
                            m_bosses[triggerData.bossIndex],
                            triggerData.bossAnimFrameDuration,
                            anim
                        );
                    });
                    t->start();
                },
                true
            ));
        } else if (triggerData.type == "DELAYED_SOUND") {
            m_triggers.append(new Trigger(
                triggerData.zone,
                SPAWN_ENEMIES,
                [this, triggerData]() {
                    QTimer *t = new QTimer(this);
                    t->setSingleShot(true);
                    t->setInterval(triggerData.soundDelayMs);
                    m_activeTimers.append(t);
                    connect(t, &QTimer::timeout, this, [this, triggerData, t]() {
                        m_activeTimers.removeOne(t);
                        t->deleteLater();
                        if (m_cleared) return;

                        if (triggerData.soundPath == "boss-fight.mp3") {
                            emit playBossFightMusic();
                        } else {
                            QSoundEffect *sound = new QSoundEffect(this);
                            sound->setSource(QUrl::fromLocalFile(
                                GameFramework::soundsPath() + "pathOfPain/" + triggerData.soundPath
                            ));
                            sound->setVolume(triggerData.soundVolume);

                            // Auto-destroy quand le son est fini
                            connect(sound, &QSoundEffect::playingChanged, sound, [sound]() {
                                if (!sound->isPlaying()) {
                                    sound->deleteLater();
                                }
                            });

                            sound->play();
                        }
                    });
                    t->start();
                },
                true
            ));
        }
    }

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

    // Créer les laser
    for (const QPointF &eclairePos: levelData.laser) {
        Sprite *pEclaire = pObstacle->getLaser();
        pEclaire->setPos(eclairePos);
        scene->addSpriteToScene(pEclaire);
        m_traps.append(pEclaire);
    }

    // Créer les laser
    for (const QPointF &eclaireNonStopPos: levelData.laserNonStop) {
        Sprite *pEclaire = pObstacle->getLaserNonStop();
        pEclaire->setPos(eclaireNonStopPos);
        scene->addSpriteToScene(pEclaire);
        m_traps.append(pEclaire);
    }

    if (levelNum == 2) {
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
    }
}

/**
* @brief Change l'animation de la porte
 * @param scene La scene principale
 */
void level::animationEnd(GameScene *scene) {
    pFinishPoint->changeFinishPointAnimation(pFinishDoor);
}

/**
 * @brief Supprime tout les éléments du level
 * @param scene La scene principale
 */
void level::clear(GameScene *scene) {
    m_cleared = true;

    // Remet les mouvement dans le bon sens
    inversed = false;

    // Supprimer tous les piques
    deleteTraps(scene);

    // Arrete et supprime tous les timers actifs
    for (QTimer *t : m_activeTimers) {
        if (t) {
            t->stop();
            t->deleteLater();
        }
    }
    m_activeTimers.clear();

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

    // Supprime les affichage du level
    for (Sprite *affichage: m_level_affichage) {
        if (affichage) {
            scene->removeSpriteFromScene(affichage);
            delete affichage;
        }
    }
    m_level_affichage.clear();

    // Nettoyer les anciens triggers
    m_triggers.clear();

    // Nettoyer les sols qui bougent
    m_movingFloors.clear();

    // Nettoyer les platformes qui bougent
    m_movingPlatforms.clear();

    // Nettoyer les boss qui bougent
    m_movingBosses.clear();

    // Supprimer la porte de fin
    if (pFinishDoor) {
        scene->removeSpriteFromScene(pFinishDoor);
        delete pFinishDoor;
        pFinishDoor = nullptr;
    }

    // Supprimer la clé de sortie
    if (pFinishKey) {
        scene->removeSpriteFromScene(pFinishKey);
        delete pFinishKey;
        pFinishKey = nullptr;
    }

    // Nettoie la liste des boss
    for (Sprite *boss : m_bosses) {
        if (boss) {
            scene->removeSpriteFromScene(boss);
            delete boss;
        }
    }
    m_bosses.clear();
}

/**
 * @brief Supprime tous les traps
 * @param scene Scene de base
 */
void level::deleteTraps(GameScene *scene) {
    for (Sprite *trap: m_traps) {
        if (trap) {
            scene->removeSpriteFromScene(trap);
            delete trap;
        }
    }
    m_traps.clear();
}

/**
 * @brief Donne la liste de tous les piques ajoutés au level
 * @return la liste des piques ajouterés au level
 */
QList<Sprite *> level::getTraps() {
    return m_traps;
}

/**
 * @brief Donne la liste de tous les trigger ajoutés au level
 * @return la liste des trigger ajoutés au level
 */
QList<Trigger *> level::getTriggers() {
    return m_triggers;
}

/**
 * @brief Donne la liste de tous les boss ajoutés au level
 * @return la liste des boss ajoutés au level
 */
QList<Sprite*> level::getBosses() {
    return m_bosses;
}

/**
 * @brief Met à jour le sol en mouvement
 * @return vrai si l'écran doit faire l'animation de tremblement, sinon false
 */
bool level::updateMovingFloor(Sprite *pPersonnage) {
    bool mustShake = false;
    for (int i = 0; i < m_movingFloors.size(); i++) {
        MovingFloor &mf = m_movingFloors[i];

        if (m_murs[30] == m_movingFloors[i].floor) {
            mustShake = true;
        }

        // Joue le son de la brique
        if (!mf.soundPlayed) {
            m_soundBrick->play();
            mf.soundPlayed = true;
        }

        if (!mf.isMoving || !mf.floor) {
            continue;
        }

        QPointF currentPos = mf.floor->pos();
        QPointF direction = mf.targetPos - currentPos;
        double distance = qSqrt(direction.x() * direction.x() + direction.y() * direction.y());
        QPointF delta(0, 0);

        if (distance < mf.speed) {
            delta = mf.targetPos - currentPos;
            mf.floor->setPos(mf.targetPos);
            mf.isMoving = false;
        } else {
            direction.setX(direction.x() / distance * mf.speed);
            direction.setY(direction.y() / distance * mf.speed);
            delta = direction;
            mf.floor->setPos(currentPos + direction);
        }

        // Vérifie si le mur touche le joueur et le pousse (uniquement pour les murs 30 et 31)
        bool isWall30or31 = (m_murs.size() > 31 &&
                            (mf.floor == m_murs[30] || mf.floor == m_murs[31]));

        if (isWall30or31 && pPersonnage && mf.floor->collidesWithItem(pPersonnage)) {
            QRectF perso = pPersonnage->sceneBoundingRect();
            QRectF mur   = mf.floor->sceneBoundingRect();

            // Pousse horizontalement
            if (delta.x() > 0 && perso.left() < mur.right()) {
                pPersonnage->setX(mur.right());
            } else if (delta.x() < 0 && perso.right() > mur.left()) {
                pPersonnage->setX(mur.left() - perso.width());
            }

            // Pousse verticalement
            if (delta.y() > 0 && perso.top() < mur.bottom()) {
                pPersonnage->setY(mur.bottom());
            } else if (delta.y() < 0 && perso.bottom() > mur.top()) {
                pPersonnage->setY(mur.top() - perso.height());
            }
        }
    }

    // Supprime les sols ayant fini de bouger
    for (int i = m_movingFloors.size() - 1; i >= 0; i--) {
        if (!m_movingFloors[i].isMoving) {
            m_movingFloors.removeAt(i);
        }
    }

    return mustShake;
}

/**
 * @brief Met à jour la plateforme en mouvement
 */
void level::updateMovingPlatforms() {
    for (int i = 0; i < m_movingPlatforms.size(); i++) {
        MovingPlatform &mp = m_movingPlatforms[i];

        if (!mp.isMoving || !mp.platform) {
            continue;
        }

        // Mise à jour de la position actuel des plateformes
        QPointF currentPos = mp.platform->pos();
        QPointF direction = mp.targetPos - currentPos;
        double distance = qSqrt(direction.x() * direction.x() + direction.y() * direction.y());

        // Vérifie si les plateformes ont terminer de bouger
        if (distance < mp.speed) {
            mp.platform->setPos(mp.targetPos);
            mp.isMoving = false;
            qDebug() << "Platforme arrivé à destination:" << mp.targetPos;
        } else {
            direction.setX(direction.x() / distance * mp.speed);
            direction.setY(direction.y() / distance * mp.speed);
            mp.platform->setPos(currentPos + direction);
        }
    }

    // Supprime les platformes qui ont fini de bouger
    for (int i = m_movingPlatforms.size() - 1; i >= 0; i--) {
        if (!m_movingPlatforms[i].isMoving) {
            m_movingPlatforms.removeAt(i);
        }
    }
}

/**
 * @brief Met à jour les bosses en mouvement
 */
void level::updateMovingBosses() {
    for (int i = 0; i < m_movingBosses.size(); i++) {
        MovingBoss &mb = m_movingBosses[i];

        if (!mb.isMoving || !mb.boss) continue;

        // Change l'animation des boss qui bouge
        if (!mb.walkStarted) {
            cBoss->changeBossAnimation(mb.boss, 150, boss::WALK);
            mb.walkStarted = true;
        }

        // Met à jour la position actuel des boss
        QPointF dir  = mb.targetPos - mb.boss->pos();
        double  dist = qSqrt(dir.x() * dir.x() + dir.y() * dir.y());

        // Vérifie si les boss ont fini de bouger
        if (dist < mb.speed) {
            mb.boss->setPos(mb.targetPos);
            mb.isMoving = false;
            cBoss->changeBossAnimation(mb.boss, 150, boss::ATTACK);
        } else {
            mb.boss->setPos(mb.boss->pos() + dir / dist * mb.speed);
        }
    }
    m_movingBosses.removeIf([](const MovingBoss &mb) { return !mb.isMoving; });
}

/**
 * @brief Met les timers en pause
 */
void level::pauseTimers() {
    for (QTimer *t : m_activeTimers) {
        if (t && t->isActive()) {
            // Stocker le temps restant avant de stopper
            t->setProperty("remainingMs", t->remainingTime());
            t->stop();
        }
    }
}

/**
 * @brief Reprend les timers
 */
void level::resumeTimers() {
    for (QTimer *t : m_activeTimers) {
        if (t && !t->isActive()) {
            int remaining = t->property("remainingMs").toInt();
            t->setInterval(remaining > 0 ? remaining : 0);
            t->start();
        }
    }
}
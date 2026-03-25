/**
  \file
  \brief    Définition de la classe levelloader.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#include "levelloader.h"

/**
 * @brief Décrypte les fichiers textes des level
 * @param levelNumber Numéro du level actuel
 * @return les données décryptées
 */
LevelData LevelLoader::loadLevel(int levelNumber) {
    LevelData data;

    // Essayer plusieurs chemins possibles
    QStringList possiblePaths = {
        QString(":/levels/level_%1.txt").arg(levelNumber), // Ressources Qt
        QString("levels/level_%1.txt").arg(levelNumber), // Relatif
        QString("../levels/level_%1.txt").arg(levelNumber), // Un dossier au-dessus
        QString("src/levels/level_%1.txt").arg(levelNumber), // Depuis src
        QString(":/levels/secret/level_%1.txt").arg(levelNumber), // Ressources Qt
        QString("levels/secret/level_%1.txt").arg(levelNumber), // Relatif
        QString("../levels/secret/level_%1.txt").arg(levelNumber), // Un dossier au-dessus
        QString("src/levels/secret/level_%1.txt").arg(levelNumber), // Depuis src
        QCoreApplication::applicationDirPath() + QString("/levels/level_%1.txt").arg(levelNumber)
    };

    QFile file;
    QString foundPath;

    // Vérifie que le chemin existe
    for (const QString &path: possiblePaths) {
        file.setFileName(path);
        if (file.exists()) {
            foundPath = path;
            qDebug() << "Fichier trouvé à:" << path;
            break;
        }
    }

    if (foundPath.isEmpty()) {
        qDebug() << "Erreur : fichier level_" << levelNumber << ".txt introuvable";
        qDebug() << "Chemins testés:";
        for (const QString &path: possiblePaths) {
            qDebug() << " -" << path;
        }
        qDebug() << "Répertoire de travail actuel:" << QDir::currentPath();
        return data;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Erreur d'ouverture:" << file.errorString();
        return data;
    }

    // Décrypte le fichier texte
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();

        // Ignorer les commentaires et lignes vides
        if (line.isEmpty() || line.startsWith("#")) {
            continue;
        }

        QStringList parts = line.split("=");
        if (parts.size() != 2) continue;

        QString key = parts[0].trimmed();
        QString value = parts[1].trimmed();

        // Parser les différents types de données
        if (key == "PLAYER_START_X") {
            // Donnée du placement X de départ du joueur
            data.playerStart.setX(value.toDouble());
        } else if (key == "PLAYER_START_Y") {
            // Donnée du placement Y de départ du joueur
            data.playerStart.setY(value.toDouble());
        } else if (key == "SPIKE") {
            // Donnée du placement des piques
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.spikes.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "FIRE") {
            // Donnée du placement des flammes
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.fire.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "LASER") {
            // Donnée du placement des laser
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.laser.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "LASER_NON_STOP") {
            // Donnée du placement des laser
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.laserNonStop.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "FINISH_DOOR") {
            // Donnée du placement de la porte de fin
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.finishDoor = QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                );
            }
        } else if (key == "KEY") {
            // Donnée du placement de la clé de sortie
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.finishKey = QPointF(
                coords[0].toDouble(),
                coords[1].toDouble()
                );
            }
        } else if (key == "BOSS") {
            // Donnée du placement des boss
            QStringList coords = value.split(",");
            if (coords.size() >= 3) {
                LevelData::BossData bd;
                bd.pos   = QPointF(coords[0].toDouble(), coords[1].toDouble());
                bd.scale = coords[2].toDouble();
                data.bosses.append(bd);
            }
        } else if (key == "PLATFORM") {
            // Donnée du placement des plateformes
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.platforms.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "TRIGGER") {
            // Donnée du placement des triggers
            QStringList params = value.split(",");
            if (params.size() >= 5) {
                LevelData::TriggerData trigger;
                trigger.type = params[0].trimmed();
                trigger.zone = QRectF(
                    params[1].toDouble(), // x
                    params[2].toDouble(), // y
                    params[3].toDouble(), // width
                    params[4].toDouble() // height
                );
                if (trigger.type == "SPAWN_SPIKE") {
                    // Donnée du placement du pique
                    trigger.spikeSpawnPos = QPointF(
                        params[5].toDouble(),
                        params[6].toDouble()
                    );
                } else if (trigger.type == "MOVE_DOOR") {
                    // Donnée du placement de la position de la porte
                    trigger.newDoorPos = QPointF(
                        params[5].toDouble(),
                        params[6].toDouble()
                    );
                } else if (trigger.type == "SPAWN_LASER") {
                    // Donnée du placement du laser
                    trigger.laserSpawnPos = QPointF(
                        params[5].toDouble(),
                        params[6].toDouble()
                    );
                    trigger.nonStop = params[7].toDouble();
                } else if (trigger.type == "SPAWN_TRIGGER_LASER" && params.size() >= 12) {
                    // Donnée du placement du laser
                    trigger.triggerZone = QRectF(
                        params[5].toDouble(),
                        params[6].toDouble(),
                        params[7].toDouble(),
                        params[8].toDouble()
                    );
                    // Position du laser que le nouveau trigger va spawner
                    trigger.triggerLaserPos = QPointF(
                        params[9].toDouble(),
                        params[10].toDouble()
                    );
                    // Type de laser (0 = normal, 1 = non-stop)
                    trigger.triggerLaserNonStop = params[11].toInt();
                } else if (trigger.type == "MOVE_FLOOR" && params.size() >= 9) {
                    // Donnée du placement du mouvement du sol
                    // Index direct dans la liste m_murs
                    trigger.floorIndex = params[5].toInt();
                    // Position cible
                    trigger.floorTargetPos = QPointF(
                        params[6].toDouble(),
                        params[7].toDouble()
                    );
                    // Vitesse de déplacement
                    trigger.floorSpeed = params[8].toDouble();
                } else if (trigger.type == "DELAYED_MOVE_FLOOR" && params.size() >= 10) {
                    // Donnée du placement du mouvement différé du sol
                    trigger.delayMs       = params[5].toInt();
                    trigger.floorIndex    = params[6].toInt();
                    trigger.floorTargetPos = QPointF(params[7].toDouble(), params[8].toDouble());
                    trigger.floorSpeed    = params[9].toDouble();

                } else if (trigger.type == "DELAYED_MOVE_PLATFORME" && params.size() >= 10) {
                    // Donnée du placement du mouvement différé d'une plateforme
                    trigger.delayMs       = params[5].toInt();
                    trigger.platformIndex    = params[6].toInt();
                    trigger.platformTargetPos = QPointF(params[7].toDouble(), params[8].toDouble());
                    trigger.platformSpeed    = params[9].toDouble();

                } else if (trigger.type == "DELAYED_MOVE_BOSS" && params.size() >= 9) {
                    // Donnée du placement du mouvement différé d'un boss
                    trigger.delayMs      = params[5].toInt();
                    trigger.bossIndex    = params[6].toInt();
                    trigger.bossTargetPos = QPointF(params[7].toDouble(), params[8].toDouble());
                    trigger.bossSpeed    = params[9].toDouble();

                } else if (trigger.type == "DELAYED_CHANGE_BOSS_ANIM" && params.size() >= 8) {
                    // Donnée de changement différé d'animation d'un boss
                    trigger.delayMs           = params[5].toInt();
                    trigger.bossIndex         = params[6].toInt();
                    trigger.bossAnimationType = params[7].trimmed();
                    trigger.bossAnimFrameDuration = params.size() >= 9 ? params[8].toInt() : 150;

                } else if (trigger.type == "DELAYED_FLIP_BOSS" && params.size() >= 7) {
                    // Donnée de changement différé du sens d'un boss
                    trigger.delayMs   = params[5].toInt();
                    trigger.bossIndex = params[6].toInt();

                } else if (trigger.type == "DELAYED_SOUND" && params.size() >= 7) {
                    // Donnée d'ajout différé de son
                    trigger.soundDelayMs = params[5].toInt();
                    trigger.soundPath    = params[6].trimmed();
                    trigger.soundVolume  = params.size() >= 8 ? params[7].toFloat() : 1.0f;
                }

                data.triggers.append(trigger);
            }
        }
    }

    file.close();
    qDebug() << "Niveau" << levelNumber << "chargé avec succès";
    return data;
}

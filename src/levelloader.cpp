/**
  Définition de la classe levelloader.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#include "levelloader.h"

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
            data.playerStart.setX(value.toDouble());
        } else if (key == "PLAYER_START_Y") {
            data.playerStart.setY(value.toDouble());
        } else if (key == "SPIKE") {
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.spikes.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "FIRE") {
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.fire.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "LASER") {
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.laser.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "LASER_NON_STOP") {
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.laserNonStop.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "FINISH_DOOR") {
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.finishDoor = QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                );
            }
        } else if (key == "KEY") {
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.finishKey = QPointF(
                coords[0].toDouble(),
                coords[1].toDouble()
                );
            }
        } else if (key == "BOSS") {
            QStringList coords = value.split(",");
            if (coords.size() >= 3) {
                LevelData::BossData bd;
                bd.pos   = QPointF(coords[0].toDouble(), coords[1].toDouble());
                bd.scale = coords[2].toDouble();
                data.bosses.append(bd);
            }


        } else if (key == "PLATFORM") {
            QStringList coords = value.split(",");
            if (coords.size() == 2) {
                data.platforms.append(QPointF(
                    coords[0].toDouble(),
                    coords[1].toDouble()
                ));
            }
        } else if (key == "TRIGGER") {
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
                    trigger.spikeSpawnPos = QPointF(
                        params[5].toDouble(),
                        params[6].toDouble()
                    );
                } else if (trigger.type == "MOVE_DOOR") {
                    trigger.newDoorPos = QPointF(
                        params[5].toDouble(),
                        params[6].toDouble()
                    );
                } else if (trigger.type == "SPAWN_LASER") {
                    trigger.laserSpawnPos = QPointF(
                        params[5].toDouble(),
                        params[6].toDouble()
                    );
                    trigger.nonStop = params[7].toDouble();
                } else if (trigger.type == "SPAWN_TRIGGER_LASER" && params.size() >= 12) {
                    // Zone du nouveau trigger à créer
                    trigger.triggerZone = QRectF(
                        params[5].toDouble(),  // x
                        params[6].toDouble(),  // y
                        params[7].toDouble(),  // width
                        params[8].toDouble()   // height
                    );
                    // Position du laser que le nouveau trigger va spawner
                    trigger.triggerLaserPos = QPointF(
                        params[9].toDouble(),
                        params[10].toDouble()
                    );
                    // Type de laser (0 = normal, 1 = non-stop)
                    trigger.triggerLaserNonStop = params[11].toInt();
                } else if (trigger.type == "MOVE_FLOOR" && params.size() >= 9) {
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
                    trigger.delayMs       = params[5].toInt();
                    trigger.floorIndex    = params[6].toInt();
                    trigger.floorTargetPos = QPointF(params[7].toDouble(), params[8].toDouble());
                    trigger.floorSpeed    = params[9].toDouble();

                } else if (trigger.type == "DELAYED_MOVE_PLATFORME" && params.size() >= 10) {
                    trigger.delayMs       = params[5].toInt();
                    trigger.platformIndex    = params[6].toInt();
                    trigger.platformTargetPos = QPointF(params[7].toDouble(), params[8].toDouble());
                    trigger.platformSpeed    = params[9].toDouble();

                } else if (trigger.type == "DELAYED_MOVE_BOSS" && params.size() >= 9) {
                    trigger.delayMs      = params[5].toInt();
                    trigger.bossIndex    = params[6].toInt();
                    trigger.bossTargetPos = QPointF(params[7].toDouble(), params[8].toDouble());
                    trigger.bossSpeed    = params[9].toDouble();

                } else if (trigger.type == "DELAYED_CHANGE_BOSS_ANIM" && params.size() >= 8) {
                    trigger.delayMs           = params[5].toInt();
                    trigger.bossIndex         = params[6].toInt();
                    trigger.bossAnimationType = params[7].trimmed();
                    trigger.bossAnimFrameDuration = params.size() >= 9 ? params[8].toInt() : 150;

                } else if (trigger.type == "DELAYED_FLIP_BOSS" && params.size() >= 7) {
                    trigger.delayMs   = params[5].toInt();
                    trigger.bossIndex = params[6].toInt();
                } else if (trigger.type == "DELAYED_SOUND" && params.size() >= 7) {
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

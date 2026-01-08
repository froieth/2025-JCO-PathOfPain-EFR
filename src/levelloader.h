/**
  Déclaration de la classe levelloader.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#ifndef PATHOFPAIN_LEVELLOADER_H
#define PATHOFPAIN_LEVELLOADER_H

#include <QCoreApplication>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QDir>
#include <QPointF>
#include <QRectF>

struct LevelData {
    QPointF playerStart;
    QList<QPointF> spikes;
    QPointF finishDoor;

    struct TriggerData {
        QString type;
        QRectF zone;
        QPointF spikeSpawnPos;
        QPointF newDoorPos;
    };

    QList<TriggerData> triggers;
};

class LevelLoader {
public:
    static LevelData loadLevel(int levelNumber) {
        LevelData data;

        // Essayer plusieurs chemins possibles
        QStringList possiblePaths = {
            QString(":/levels/level_%1.txt").arg(levelNumber),  // Ressources Qt
            QString("levels/level_%1.txt").arg(levelNumber),     // Relatif
            QString("../levels/level_%1.txt").arg(levelNumber),  // Un dossier au-dessus
            QString("src/levels/level_%1.txt").arg(levelNumber), // Depuis src
            QCoreApplication::applicationDirPath() + QString("/levels/level_%1.txt").arg(levelNumber)
        };

        QFile file;
        QString foundPath;

        for (const QString& path : possiblePaths) {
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
            for (const QString& path : possiblePaths) {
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
            } else if (key == "FINISH_DOOR") {
                QStringList coords = value.split(",");
                if (coords.size() == 2) {
                    data.finishDoor = QPointF(
                        coords[0].toDouble(),
                        coords[1].toDouble()
                    );
                }
            } else if (key == "TRIGGER") {
                QStringList params = value.split(",");
                if (params.size() >= 7) {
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
                        // TODO : Faire pour que la nouvelle porte se positionne au bon endroit
                    } else if (trigger.type == "FINISH_DOOR") {
                        trigger.newDoorPos = QPointF(
                            params[5].toDouble(),
                            params[6].toDouble()
                        );
                    }
                    data.triggers.append(trigger);
                }
            }
        }

        file.close();
        qDebug() << "Niveau" << levelNumber << "chargé avec succès";
        return data;
    }
};

#endif //PATHOFPAIN_LEVELLOADER_H

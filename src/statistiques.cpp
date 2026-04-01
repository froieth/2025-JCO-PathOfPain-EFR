/**
  \file
  \brief    Définition de la classe statistiques.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#include <fstream>
#include <filesystem>
#include "statistiques.h"
#include <QCoreApplication>
#include <QFile>

/**
 * @brief Défini le chemin correct du fichier de la progression des levels
 * @return le chemin du fichier progressionLevel
 */
static std::string getProgressionFilePath() {
    QString path = QCoreApplication::applicationDirPath() + "/levels/progressionLevel.txt";
    if (QFile::exists(QCoreApplication::applicationDirPath() + "/levels"))
        return path.toStdString();
    return "../levels/progressionLevel.txt";
}

/**
 * @brief Initialise les statistiques
 * @param nbreLVL Le nombre de level total
 */
statistiques::statistiques(int nbreLVL) {
    std::ifstream fileIn(getProgressionFilePath());

    if (!fileIn.good() || fileIn.peek() == std::ifstream::traits_type::eof()) {
        // Fichier vide ou inexistant
        LVLatteint.clear();
        for (int i = 0; i < nbreLVL; i++) {
            LVLatteint.append(i == 0);
        }
    } else {
        // Fichier existant
        LVLatteint.clear();
        int value;
        while (fileIn >> value) {
            LVLatteint.append(value == 1);
        }

        // Ajuster si le nombre de niveaux a changé
        while (LVLatteint.size() < nbreLVL) {
            LVLatteint.append(false);  // Ajouter de nouveaux niveaux verrouillés
        }
        while (LVLatteint.size() > nbreLVL) {
            LVLatteint.removeLast();  // Supprimer les niveaux en trop
        }
    }
    fileIn.close();

    // Sauvegarder l'état mis à jour
    std::ofstream fileOut(getProgressionFilePath(), std::ios::trunc);
    for (bool lvl : LVLatteint) {
        fileOut << (lvl ? 1 : 0) << "\n";
    }
    fileOut.close();
}

/**
 * @brief Démarre le chronomètre
 */
void statistiques::startTimer() {
    debut = std::chrono::steady_clock::now();
    timerEnCours = true;
}

/**
 * @brief Arrete le chronomètre
 */
void statistiques::stopTimer() {
    if (timerEnCours) {
        fin = std::chrono::steady_clock::now();
        m_accumulatedSeconds += std::chrono::duration_cast<std::chrono::seconds>(fin - debut).count();
        timerEnCours = false;
    }
}

/**
 * @brief Calcule le temps du chronomètre
 * @return le temps calculé par le chronomètre
 */
int statistiques::getTotalSeconds() const {
    if (timerEnCours) {
        // Si le timer tourne encore (appel en cours de jeu)
        auto now = std::chrono::steady_clock::now();
        return m_accumulatedSeconds + std::chrono::duration_cast<std::chrono::seconds>(now - debut).count();
    }
    return m_accumulatedSeconds;
}

/**
 * Permet d'obtenir le temps sous format : H M S
 * @param seconds Total de seconds calculé par le chronomètre
 * @return le temps sous format : H M S
 */
QList<int> statistiques::getTotalTime(int seconds) {
    QList<int> totalTime = {0, 0, seconds};

    bool finished = false;

    // Change le format du temps
    do {
        if (totalTime[2] >= 60) {
            totalTime[1] += 1;
            totalTime[2] -= 60;
        } else if (totalTime[1] >= 60) {
            totalTime[0] += 1;
            totalTime[1] -= 60;
        } else {
            finished = true;
        }
    } while (!finished);

    return totalTime;
}

/**
 * @brief Change la valeur du level associé
 * @param levelAtteint Le numéro du level qui vient d'être completé
 */
void statistiques::levelComplete(int levelAtteint) {
    if (levelAtteint <= 0 || levelAtteint > LVLatteint.size() - 1)
        return;

    LVLatteint[levelAtteint] = true;

    // Réécriture complète du fichier de progression
    std::ofstream fileOut(getProgressionFilePath(), std::ios::trunc);

    for (bool lvl : LVLatteint) {
    fileOut << (lvl ? 1 : 0) << "\n";
    }

    fileOut.close();
}

/**
 * @brief Réinitialise les statistiques du joueur
 */
void statistiques::reset() {
    m_accumulatedSeconds = 0;
    nbreMort = 0;
}
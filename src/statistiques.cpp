#include <fstream>
#include <filesystem>

#include "statistiques.h"

//! Initialise les statistiques
//! @param nbreLVL Le nombre de level total
statistiques::statistiques(int nbreLVL) {
    std::ifstream fileIn("../levels/progressionLevel.txt");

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
    std::ofstream fileOut("../levels/progressionLevel.txt", std::ios::trunc);
    for (bool lvl : LVLatteint) {
        fileOut << (lvl ? 1 : 0) << "\n";
    }
    fileOut.close();
}


//! Démarre le chronomètre
void statistiques::startTimer() {
    debut = std::chrono::steady_clock::now();
    timerEnCours = true;
}

//! Arrete le chronomètre
void statistiques::stopTimer() {
    if (timerEnCours) {
        fin = std::chrono::steady_clock::now();
        timerEnCours = false;
    }
}

//! Calcule le temps du chronomètre
//! @return le temps du chronomètre
int statistiques::getTotalSeconds() const {
    return std::chrono::duration_cast<std::chrono::seconds>(fin - debut).count();
}

QList<int> statistiques::getTotalTime(int seconds) {
    QList<int> totalTime = {0, 0, seconds};

    bool finished = false;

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

//! Change la valeur du level associé
//! @param levelAtteint Le numéro du level qui vient d'être completé
void statistiques::levelComplete(int levelAtteint) {

    if (levelAtteint <= 0 || levelAtteint > LVLatteint.size() - 1)
        return;

    LVLatteint[levelAtteint] = true;

    // réécriture complète du fichier
    std::ofstream fileOut("../levels/progressionLevel.txt", std::ios::trunc);

    for (bool lvl : LVLatteint) {
    fileOut << (lvl ? 1 : 0) << "\n";
    }

    fileOut.close();
}

void statistiques::reset() {
    nbreMort = 0;
}
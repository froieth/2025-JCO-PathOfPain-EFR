#include <fstream>
#include <filesystem>

#include "statistiques.h"

//! Initialise les statistiques
//! @param nbreLVL Le nombre de level total
statistiques::statistiques(int nbreLVL) {

    std::ifstream fileIn("../levels/progressionLevel.txt");

    if (!fileIn.good() || fileIn.peek() == std::ifstream::traits_type::eof()) {

        LVLatteint.clear();

        for (int i = 0; i < nbreLVL; i++) {
            if (i == 0)
                LVLatteint.append(true);
            else
                LVLatteint.append(false);
        }

        fileIn.close();

        // écrire l'état initial dans le fichier
        std::ofstream fileOut("../levels/progressionLevel.txt", std::ios::trunc);
        for (bool lvl : LVLatteint) {
            fileOut << (lvl ? 1 : 0) << "\n";
        }
        fileOut.close();
    }
    // Si le fichier contient qqc
    else {
        LVLatteint.clear();
        int value;

        while (fileIn >> value) {
            LVLatteint.append(value == 1);
        }

        fileIn.close();
    }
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
long long statistiques::getTotalSeconds() const {
    return std::chrono::duration_cast<std::chrono::seconds>(fin - debut).count();
}

//! Change la valeur du level associé
//! @param levelAtteint Le numéro du level qui vient d'être completé
void statistiques::levelComplete(int levelAtteint) {

    if (levelAtteint <= 0 || levelAtteint > LVLatteint.size())
        return;

    LVLatteint[levelAtteint] = true;

    // réécriture complète du fichier
    std::ofstream fileOut("../levels/progressionLevel.txt", std::ios::trunc);

    for (bool lvl : LVLatteint) {
        fileOut << (lvl ? 1 : 0) << "\n";
    }

    fileOut.close();
}

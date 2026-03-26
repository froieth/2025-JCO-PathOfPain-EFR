/**
  \file
  \brief    Déclaration de la classe statistiques.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#ifndef PATHOFPAIN_STATISTIQUES_H
#define PATHOFPAIN_STATISTIQUES_H
#include <chrono>
#include <QList>

/**
 * @brief Cette classe permet de calculer les statistiques du joueur
 */
class statistiques {
public:
    explicit statistiques(int nbreLVL);
    void levelComplete(int levelAtteint);
    void startTimer();
    void stopTimer();
    void reset();
    int getTotalSeconds() const;
    QList<int> getTotalTime(int seconds);

    int nbreMort = 0;
    QList<bool> LVLatteint;

private:
    std::chrono::steady_clock::time_point debut;
    std::chrono::steady_clock::time_point fin;
    bool timerEnCours = false;
    int m_accumulatedSeconds = 0;

};


#endif //PATHOFPAIN_STATISTIQUES_H
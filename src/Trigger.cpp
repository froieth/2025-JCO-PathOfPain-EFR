/**
  \file
  \brief    Définition de la classe Trigger.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#include "Trigger.h"

/**
 * @brief Vérifie si un trigger est touché
 * @param playerRect Position du personnage
 * @return vrai si le trigger est valide, false sinon
 */
bool Trigger::checkTrigger(QRectF playerRect) {
    if (m_triggered && m_oneTime) {
        return false;
    }

    if (m_zone.intersects(playerRect)) {
        m_callback();
        m_triggered = true;
        return true;
    }
    return false;
}

/**
 * @brief Vérifie le trigger
 * @return vrai si le trigger est valide, false sinon
 */
bool Trigger::isTriggered() const {
    return m_triggered;
}

/**
 * @brief Réinitialise les triggers
 */
void Trigger::reset() {
    m_triggered = false;
}
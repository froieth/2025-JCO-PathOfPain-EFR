//
// Created by froieth on 18.12.2025.
/**
  Définition de la classe trigger.
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */

#include "Trigger.h"

//! Vérifie si un trigger est touché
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

bool Trigger::isTriggered() const {
    return m_triggered;
}

void Trigger::reset() {
    m_triggered = false;
}
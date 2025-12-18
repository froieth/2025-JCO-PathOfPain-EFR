//
// Created by froieth on 18.12.2025.
//

#include "Trigger.h"

bool Trigger::checkTrigger(QRectF playerRect) {
    if (m_triggered && m_oneTime) {
        return false;  // Déjà déclenché et usage unique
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
/**
  \file
  \brief    Déclaration de la classe Trigger.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#ifndef PATHOFPAIN_TRIGGER_H
#define PATHOFPAIN_TRIGGER_H


#include <QRectF>
#include <functional>

enum TriggerType {
    DIALOG,
    SPAWN_ENEMIES
};

/**
 * @brief Cette classe permet de gérer les triggers
 */
class Trigger {
public:
    Trigger(QRectF zone, TriggerType type, std::function<void()> callback, bool oneTime = true)
        : m_zone(zone), m_type(type), m_callback(callback), m_oneTime(oneTime), m_triggered(false) {}

    bool checkTrigger(QRectF playerRect);

    void reset();
    bool isTriggered() const;

private:
    QRectF m_zone;
    TriggerType m_type;
    std::function<void()> m_callback;
    bool m_oneTime;
    bool m_triggered;
};

#endif
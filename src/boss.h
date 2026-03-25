/**
  \file
  \brief    Déclaration de la class boss.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#ifndef PATHOFPAIN_BOSS_H
#define PATHOFPAIN_BOSS_H
#include "sprite.h"

/**
 * @brief Classe qui permet de gérer les boss
 */
class boss : public Sprite {
    public:
        explicit boss();
        enum BossAnimation {
            DANCE,
            IDLE,
            ATTACK,
            WALK
        };
        Sprite* getBoss(float scale);
        void changeBossAnimation(Sprite* pBoss, int frameDuration, BossAnimation animation);

    private:
        QStringList m_dance_animation;
        QStringList m_idle_animation;
        QStringList m_attack_animation;
        QStringList m_walk_animation;
        BossAnimation actualBossAnimation;
};


#endif //PATHOFPAIN_BOSS_H
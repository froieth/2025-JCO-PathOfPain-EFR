//
// Created by froieth on 26.02.2026.
//

#ifndef PATHOFPAIN_BOSS_H
#define PATHOFPAIN_BOSS_H
#include "sprite.h"


class boss {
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
        BossAnimation getActualBossAnimation();

    private:
        QStringList m_dance_animation;
        QStringList m_idle_animation;
        QStringList m_attack_animation;
        QStringList m_walk_animation;
        BossAnimation actualBossAnimation;
};


#endif //PATHOFPAIN_BOSS_H
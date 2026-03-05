//
// Created by froieth on 26.02.2026.
//

#include "boss.h"

#include "resources.h"

boss::boss() {
    m_entry_animation = {
        // "pathOfPain/boss/entrée/entree_1-7.png",
        // "pathOfPain/boss/entrée/entree_2-6.png",
        "pathOfPain/boss/entrée/entree_3-5.png",
        "pathOfPain/boss/entrée/entree_4.png",
        "pathOfPain/boss/entrée/entree_3-5.png",
        // "pathOfPain/boss/entrée/entree_2-6.png",
        // "pathOfPain/boss/entrée/entree_1-7.png",
        // "pathOfPain/boss/entrée/entree_8-12.png",
        "pathOfPain/boss/entrée/entree_9-11.png",
        "pathOfPain/boss/entrée/entree_10.png",
        "pathOfPain/boss/entrée/entree_9-11.png",
        // "pathOfPain/boss/entrée/entree_8-12.png",
    };

    // TODO : refaire l'animation static
    m_idle_animation = {
        "pathOfPain/boss/static/static_1-5.png",
        "pathOfPain/boss/static/static_2-4.png",
        "pathOfPain/boss/static/static_3.png",
        "pathOfPain/boss/static/static_2-4.png",
        "pathOfPain/boss/static/static_1-5.png",
        "pathOfPain/boss/static/static_6-10.png",
        "pathOfPain/boss/static/static_7-9.png",
        "pathOfPain/boss/static/static_8.png",
        "pathOfPain/boss/static/static_7-9.png",
        "pathOfPain/boss/static/static_6-10.png",
    };

    for (int imageNumber = 1; imageNumber <= 8; imageNumber++) {
        m_attack_animation.append(QString("pathOfPain/boss/attaque/Alien-Attaque_%1.png").arg(imageNumber));
    }

    for (int imageNumber = 1; imageNumber <= 5; imageNumber++) {
        m_walk_animation.append(QString("pathOfPain/boss/mouvement/mouvement_%1.png").arg(imageNumber));
    }
}

Sprite* boss::getBoss() {
    Sprite* pBoss = new Sprite(GameFramework::imagesPath() + "pathOfPain/boss/attaque/Alien-Attaque_1.png");
    changeBossAnimation(pBoss, 100, ATTACK);
    pBoss->setScale(5);
    return pBoss;
}


void boss::changeBossAnimation(Sprite* pBoss, int frameDuration, BossAnimation animation) {

    pBoss->clearAnimationFrames();
    switch (animation) {
        case ENTRY:
            for (const QString &frame: m_entry_animation)
                pBoss->addAnimationFrame(GameFramework::imagesPath() + frame);
            break;
        case IDLE:
            for (const QString &frame: m_idle_animation)
                pBoss->addAnimationFrame(GameFramework::imagesPath() + frame);
            break;
        case ATTACK:
            for (const QString &frame: m_attack_animation)
                pBoss->addAnimationFrame(GameFramework::imagesPath() + frame);
            break;
        case WALK:
            for (const QString &frame: m_walk_animation)
                pBoss->addAnimationFrame(GameFramework::imagesPath() + frame);
    }

    pBoss->startAnimation(frameDuration);
    actualBossAnimation = animation;
}


boss::BossAnimation boss::getActualBossAnimation() {
    return actualBossAnimation;
}
/**
  \file
  \brief    Définition de la classe boss.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#include "boss.h"
#include "resources.h"

/**
 * @brief Créer une classe pour gérer les boss
 */
boss::boss() {
    // Animation de dance du boss
    m_dance_animation = {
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

    // Animation statique du boss
    m_idle_animation = {
        "pathOfPain/boss/static/static_1.png",
        "pathOfPain/boss/static/static_2.png",
        "pathOfPain/boss/static/static_3.png",
        "pathOfPain/boss/static/static_4.png",
    };

    // Animation d'attaque du boss
    for (int imageNumber = 0; imageNumber <= 8; imageNumber++) {
        m_attack_animation.append(QString("pathOfPain/boss/attaque/Alien-Attaque_%1.png").arg(imageNumber));
    }
    for (int i = 0; i < m_idle_animation.count(); i++) {
        m_attack_animation.append(m_idle_animation.at(i));
    }

    // Animation de marche du boss
    for (int imageNumber = 1; imageNumber <= 5; imageNumber++) {
        m_walk_animation.append(QString("pathOfPain/boss/mouvement/mouvement_%1.png").arg(imageNumber));
    }
}

/**
 * @brief Permet d'obtenir un boss avec une taille définissable
 * @param scale Taille du boss souhaité
 * @return le sprite d'un boss
 */
Sprite* boss::getBoss(float scale) {
    Sprite* pBoss = new Sprite(GameFramework::imagesPath() + "pathOfPain/boss/attaque/Alien-Attaque_1.png");
    changeBossAnimation(pBoss, 100, DANCE);
    pBoss->setScale(scale);
    return pBoss;
}

/**
 * @brief Change l'animation du boss passé en paramètre
 * @param pBoss Boss auquel il faut changer l'animation
 * @param frameDuration Durée des frame de la nouvelle animation
 * @param animation Animation à appliquer
 */
void boss::changeBossAnimation(Sprite* pBoss, int frameDuration, BossAnimation animation) {
    pBoss->stopAnimation();
    pBoss->clearAnimationFrames();

    // Applique l'animation choisi
    switch (animation) {
        case DANCE:
            for (const QString &frame: m_dance_animation)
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


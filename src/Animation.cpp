//
// Created by froieth on 22.01.2026.
//

#include "Animation.h"

#include "gamescene.h"
#include "resources.h"
#include "sprite.h"


void Animation::playCutscene(Sprite* m_pPersonnage, GameScene* m_pScene, TypeAnimation animationType) {
    m_pPersonnage->hide();  // Cacher le personnage

    // Créer un sprite pour la cutscene (comme l'explosion)
    m_pCutsceneSprite = new Sprite();


    // Ajouter toutes les images de la "vidéo"
    QStringList frames;
    switch (animationType) {
        START:
            frames = m_animationStart;
            break;
        END:
            frames = m_animationEnd;
            break;
        // default:
        //     return;
    }

    for (const QString &frame: frames)
        m_pCutsceneSprite->addAnimationFrame(GameFramework::imagesPath() + frame);

    // Positionner et dimensionner la cutscene
    m_pCutsceneSprite->setPos(0, 0);  // Plein écran
    m_pCutsceneSprite->setScale(
        m_pScene->width() / m_pCutsceneSprite->width()  // Adapter à la taille de l'écran
    );

    // Ajouter à la scène et démarrer
    m_pScene->addSpriteToScene(m_pCutsceneSprite);
    m_pCutsceneSprite->startAnimationOnce(50);  // 50ms entre chaque frame
}

// Fonction appelée à la fin de la cutscene
void Animation::onCutsceneFinished(GameScene* m_pScene) {
    // Nettoyer la cutscene
    if (m_pCutsceneSprite) {
        m_pScene->removeSpriteFromScene(m_pCutsceneSprite);
        delete m_pCutsceneSprite;
        m_pCutsceneSprite = nullptr;
    }


}

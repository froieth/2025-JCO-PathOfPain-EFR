//
// Created by froieth on 22.01.2026.
//

#ifndef PATHOFPAIN_ANIMATION_H
#define PATHOFPAIN_ANIMATION_H
#include "sprite.h"


class Animation {
public:
    enum TypeAnimation {
        START,
        END
    };
    void playCutscene(Sprite* m_pPersonnage, GameScene* m_pScene, TypeAnimation animationType);
    void onCutsceneFinished(GameScene* m_pScene);

private:
    Sprite* m_pCutsceneSprite = nullptr;
    QStringList m_animationStart;
    QStringList m_animationEnd;
};


#endif //PATHOFPAIN_ANIMATION_H
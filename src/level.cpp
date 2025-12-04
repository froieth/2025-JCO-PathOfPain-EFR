#include "level.h"
#include "gamecore.h"

void loadLevel1(GameScene* scene) {
    int W = scene->width();
    int H = scene->height();

    // --- murs ---
    QPixmap wallTexture(20, 20);
    wallTexture.fill(Qt::gray);

    // Mur gauche
    Sprite* wallLeft = new Sprite(wallTexture);
    wallLeft->setPos(0, 0);
    wallLeft->setScale(H / wallLeft->height());
    scene->addSpriteToScene(wallLeft);

    // Mur droit
    Sprite* wallRight = new Sprite(wallTexture);
    wallRight->setPos(W - wallRight->width(), 0);
    wallRight->setScale(H / wallRight->height());
    scene->addSpriteToScene(wallRight);

    // Plafond
    Sprite* ceiling = new Sprite(wallTexture);
    ceiling->setPos(0, 0);
    ceiling->setScale(W / ceiling->width());
    scene->addSpriteToScene(ceiling);

    // Sol
    Sprite* floor = new Sprite(wallTexture);
    floor->setPos(0, H - floor->height());
    floor->setScale(W / floor->width());
    scene->addSpriteToScene(floor);

    // --- personnage ---
    QPixmap pixmap(50, 100);
    pixmap.fill(Qt::red);
    Sprite* pPersonnage = new Sprite(pixmap);
    scene->addSpriteToScene(pPersonnage);
    pPersonnage->setPos(W / 2.0, H - 100);

    // --- plateformes / obstacles propres au niveau 1 ---
    // Exemple : ajouter quelques plateformes ou blocs
}


/**
  Fichier qui contient toute la logique du jeu.
  
  @author   JCO
  @date     Février 2014
 */
#include "gamecore.h"

#include <cmath>
#include <QDebug>
#include <QSettings>
#include "gamescene.h"
#include "gamecanvas.h"
#include "resources.h"
#include "utilities.h"
#include "level.h"

const int SCENE_WIDTH = 1280;
const int SCENE_HEIGHT = 720;
const int PERSONNAGE_SPEED = 500;

//! Initialise le contrôleur de jeu.
//! \param pGameCanvas  GameCanvas pour lequel cet objet travaille.
//! \param pParent      Pointeur sur le parent (afin d'obtenir une destruction automatique de cet objet).
GameCore::GameCore(GameCanvas* pGameCanvas, QObject* pParent) : QObject(pParent) {

    // Mémorise l'accès au canvas (qui gère le tick et l'affichage d'une scène)
    m_pGameCanvas = pGameCanvas;

    // Créé la scène de base et indique au canvas qu'il faut l'afficher.
    m_pScene = pGameCanvas->createScene(0, 0, SCENE_WIDTH, SCENE_HEIGHT);
    // Si on veut une scène dont les dimensions sont proportionnelles à celles de l'écran : createScene(0, 0, SCENE_WIDTH, SCENE_WIDTH / GameFramework::screenRatio());
    // Si on veut une scène dont les dimensions correspondent à celle de la fenêtre : createScene(0, 0, pGameCanvas->gameView()->size().width(), pGameCanvas->gameView()->size().height());
    pGameCanvas->setCurrentScene(m_pScene);

    // Trace un rectangle blanc tout autour des limites de la scène.
    m_pScene->addRect(m_pScene->sceneRect(), QPen(Qt::white));

    // Instancier et initialiser les sprite ici :
    QPixmap pixmap(50, 100);
    pixmap.fill(Qt::red);

    Sprite* pPersonnage = new Sprite(pixmap);
    m_pScene->addSpriteToScene(pPersonnage);
    pPersonnage->setPos(m_pScene->width() / 2.0, m_pScene->height() / 2.0);
    m_pPersonnage = pPersonnage;

    level* pLevel = new level();
    pLevel->load(m_pScene, 1);

    // Démarre le tick pour que les animations qui en dépendent fonctionnent correctement.
    // Attention : il est important que l'enclenchement du tick soit fait vers la fin de cette fonction,
    // sinon le temps passé jusqu'au premier tick (ElapsedTime) peut être élevé et provoquer de gros
    // déplacements, surtout si le déboggueur est démarré.
    m_pGameCanvas->startTick();
}

//! Destructeur de GameCore : efface les scènes
GameCore::~GameCore() {
    delete m_pScene;
    m_pScene = nullptr;
}

//! Traite la pression d'une touche.
//! \param key Numéro de la touche (voir les constantes Qt)
//!
void GameCore::keyPressed(int key) {
    emit notifyKeyPressed(key);
    switch (key) {
        case Qt::Key_Left:
            m_personnageDirection = -1;
            break;
        case Qt::Key_Right:
            m_personnageDirection = 1;
            break;
        case Qt::Key_Up:
            if (!m_isJumping) {
                m_velocityY = - JUMP_FORCE;
                m_isJumping = true;
            }
            break;
    }
}

//! Traite le relâchement d'une touche.
//! \param key Numéro de la touche (voir les constantes Qt)
void GameCore::keyReleased(int key) {
    emit notifyKeyReleased(key);
    if (key == Qt::Key_Left && m_personnageDirection == -1) {
        m_personnageDirection = 0;
    } else if (key == Qt::Key_Right && m_personnageDirection == 1) {
        m_personnageDirection = 0;
    }
}

//! Cadence.
//! \param elapsedTimeInMilliseconds  Temps écoulé depuis le dernier appel.
void GameCore::tick(long long elapsedTimeInMilliseconds) {

    double dt = elapsedTimeInMilliseconds / 1000.0;

    // ------------------------
    //  MOUVEMENT HORIZONTAL
    // ------------------------
    double personnageMovement =
        m_personnageDirection * PERSONNAGE_SPEED * dt;

    m_pPersonnage->setX(m_pPersonnage->x() + personnageMovement);

    if (m_pPersonnage->right() > m_pScene->width())
        m_pPersonnage->setX(m_pScene->width() - m_pPersonnage->width());
    else if (m_pPersonnage->left() < 0)
        m_pPersonnage->setX(0);


    // ------------------------
    //  GRAVITÉ + SAUT
    // ------------------------
    m_velocityY += GRAVITY * dt;
    m_pPersonnage->setY(m_pPersonnage->y() + m_velocityY * dt);


    // ------------------------
    //  COLISION AVEC TOUTES LES SURFACES
    // ------------------------
    QList<QGraphicsItem*> collisions = m_pPersonnage->collidingItems();

    bool onSurface = false;

    for (QGraphicsItem* item : collisions) {

        if (item == nullptr) continue;

        QRectF perso = m_pPersonnage->sceneBoundingRect();
        QRectF obj   = item->sceneBoundingRect();

        // ------------- Collision par le dessus -------------
        if (perso.bottom() >= obj.top() &&
            perso.bottom() <= obj.top() + 20 &&
            m_velocityY > 0) {

            m_pPersonnage->setY(obj.top() - perso.height());
            m_velocityY = 0;
            m_isJumping = false;
            onSurface = true;
            }

        // ------------- Collision par le dessous (plafond) -------------
        else if (perso.top() <= obj.bottom() &&
                 perso.top() >= obj.bottom() - 20 &&
                 m_velocityY < 0) {

            m_pPersonnage->setY(obj.bottom());
            m_velocityY = 0;
                 }

        // ------------- Collision par la gauche -------------
        if (perso.left() <= obj.right() &&
            perso.right() > obj.right() &&
            perso.bottom() > obj.top() + 2 &&
            perso.top() < obj.bottom() - 2) {

            m_pPersonnage->setX(obj.right());
            }

        // ------------- Collision par la droite -------------
        else if (perso.right() >= obj.left() &&
                 perso.left() < obj.left() &&
                 perso.bottom() > obj.top() + 2 &&
                 perso.top() < obj.bottom() - 2) {

            m_pPersonnage->setX(obj.left() - perso.width());
        }
    }

    // ------------------------
    //  SOL DE LA SCÈNE
    // ------------------------
    double groundY = m_pScene->height() - m_pPersonnage->height();

    if (!onSurface && m_pPersonnage->y() > groundY) {
        m_pPersonnage->setY(groundY);
        m_velocityY = 0;
        m_isJumping = false;
    }
}


//! La souris a été déplacée.
//! Pour que cet événement soit pris en compte, la propriété MouseTracking de GameView
//! doit être enclenchée avec GameCanvas::startMouseTracking().
void GameCore::mouseMoved(QPointF newMousePosition) {
    emit notifyMouseMoved(newMousePosition);
}

//! Traite l'appui sur un bouton de la souris.
void GameCore::mouseButtonPressed(QPointF mousePosition, Qt::MouseButtons buttons) {
    emit notifyMouseButtonPressed(mousePosition, buttons);
}

//! Traite le relâchement d'un bouton de la souris.
void GameCore::mouseButtonReleased(QPointF mousePosition, Qt::MouseButtons buttons) {
    emit notifyMouseButtonReleased(mousePosition, buttons);
}



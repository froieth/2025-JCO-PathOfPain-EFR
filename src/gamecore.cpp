/**
  Fichier qui contient toute la logique du jeu.
  
  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */
#include "gamecore.h"

#include <cmath>
#include <QDebug>
#include <QSettings>
#include "gamescene.h"
#include "gamecanvas.h"
#include "gameview.h"
#include "resources.h"
#include "utilities.h"
#include "level.h"

const int SCENE_WIDTH = 1400;// De base c'est 1280
const int SCENE_HEIGHT = 800;// De base c'est 720
const int PERSONNAGE_SPEED = 400;

//! Initialise le contrôleur de jeu.
//! \param pGameCanvas  GameCanvas pour lequel cet objet travaille.
//! \param pParent      Pointeur sur le parent (afin d'obtenir une destruction automatique de cet objet).
GameCore::GameCore(GameCanvas* pGameCanvas, QObject* pParent) : QObject(pParent) {
    // Animation static
    m_animIdle = {
        "pathOfPain/static/static_1.png",
        "pathOfPain/static/static_2.png",
        "pathOfPain/static/static_3.png",
        "pathOfPain/static/static_2.png",
        "pathOfPain/static/static_1.png",
        "pathOfPain/static/static_left_1.png",
        "pathOfPain/static/static_left_2.png",
        "pathOfPain/static/static_left_3.png",
        "pathOfPain/static/static_left_2.png",
        "pathOfPain/static/static_left_1.png"
    };

    // Animation droite
    m_animRight = {
        "pathOfPain/running/Perso_running_1.png",
        "pathOfPain/running/Perso_running_2.png",
        "pathOfPain/running/Perso_running_3.png",
        "pathOfPain/running/Perso_running_4.png",
        "pathOfPain/running/Perso_running_5.png",
        "pathOfPain/running/Perso_running_6.png",
        "pathOfPain/running/Perso_running_7.png",
        "pathOfPain/running/Perso_running_8.png"
    };

    // Animation gauche
    m_animLeft = {
        "pathOfPain/running/Perso_running_left_1.png",
        "pathOfPain/running/Perso_running_left_2.png",
        "pathOfPain/running/Perso_running_left_3.png",
        "pathOfPain/running/Perso_running_left_4.png",
        "pathOfPain/running/Perso_running_left_5.png",
        "pathOfPain/running/Perso_running_left_6.png",
        "pathOfPain/running/Perso_running_left_7.png",
        "pathOfPain/running/Perso_running_left_8.png"
    };

    // Mémorise l'accès au canvas (qui gère le tick et l'affichage d'une scène)
    m_pGameCanvas = pGameCanvas;

    // Créé la scène de base et indique au canvas qu'il faut l'afficher.
    m_pScene = pGameCanvas->createScene(0, 0, SCENE_WIDTH, SCENE_HEIGHT);
    // Si on veut une scène dont les dimensions sont proportionnelles à celles de l'écran : createScene(0, 0, SCENE_WIDTH, SCENE_WIDTH / GameFramework::screenRatio());
    // Si on veut une scène dont les dimensions correspondent à celle de la fenêtre : createScene(0, 0, pGameCanvas->gameView()->size().width(), pGameCanvas->gameView()->size().height());
    pGameCanvas->setCurrentScene(m_pScene);
    // Remettre à la fin pour le fond
    //m_pScene->setBackgroundColor(Qt::white);
    //m_pScene->setBackgroundImage(QImage(GameFramework::imagesPath()+"pathOfPain/background/background_1.jpg"));


    // Instancier et initialiser les sprite ici :
    Sprite* pPersonnage = new Sprite(GameFramework::imagesPath() + "pathOfPain/static/Face.png");
    pPersonnage->setScale(1.3);
    m_pScene->addSpriteToScene(pPersonnage);
    m_pPersonnage = pPersonnage;

    pLevel = new level();
    pLevel->load(m_pScene, m_pPersonnage, levelActuel);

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
        case Qt::Key_A:
        case Qt::Key_Left:
            m_personnageDirection = -1;
            break;
        case Qt::Key_D:
        case Qt::Key_Right:
            m_personnageDirection = 1;
            break;
        case Qt::Key_W:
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
    if (key == Qt::Key_Left && m_personnageDirection == -1 || key == Qt::Key_A && m_personnageDirection == -1) {
        m_personnageDirection = 0;
    } else if (key == Qt::Key_Right && m_personnageDirection == 1 || key == Qt::Key_D && m_personnageDirection == 1) {
        m_personnageDirection = 0;
    } else {
        switch (key) {
            case Qt::Key_R:
                if (levelActuel != 1) {
                    levelActuel--;
                }
            case Qt::Key_Space:
                resetLevel();
                break;
        }
    }
}

//! Cadence.
//! \param elapsedTimeInMilliseconds  Temps écoulé depuis le dernier appel.
void GameCore::tick(long long elapsedTimeInMilliseconds) {

    if (m_screenShake) {
        int intensity = 6;

        int dx = (rand() % (intensity * 2)) - intensity;
        int dy = (rand() % (intensity * 2)) - intensity;

        m_pGameCanvas->gameView()->move(
            m_windowOrigin.x() + dx,
            m_windowOrigin.y() + dy
        );

        m_shakeTime -= elapsedTimeInMilliseconds;
        if (m_shakeTime <= 0) {
            m_screenShake = false;
            m_pGameCanvas->gameView()->move(m_windowOrigin);
        }
    }



    // Si le personnage est mort, on ne traite RIEN (pas de mouvement, pas de gravité)
    if (m_etatPersonnage == DEAD) {
        return;  // ← Sortir immédiatement de tick()
    }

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


    //---------------------
    // CHANGEMENT D'ANIMATION
    //---------------------
    if (m_personnageDirection == 1 && m_lastDirection != 1) {
        playAnimation(m_pPersonnage, m_animRight);
        m_lastDirection = 1;
    }
    else if (m_personnageDirection == -1 && m_lastDirection != -1) {
        playAnimation(m_pPersonnage, m_animLeft);
        m_lastDirection = -1;
    }
    else if (m_personnageDirection == 0 && m_lastDirection != 0) {
        playAnimation(m_pPersonnage, m_animIdle);
        m_lastDirection = 0;
    }

    // ------------------------
    //  COLISION AVEC TOUTES LES SURFACES
    // ------------------------
    QList<QGraphicsItem*> collisions = m_pPersonnage->collidingItems();

    bool onSurface = false;
    bool deadThisTick = false;

    for(QGraphicsItem* item : collisions) {
        if(!item) continue;

        QRectF perso = m_pPersonnage->sceneBoundingRect();
        QRectF obj = item->sceneBoundingRect();

        // --- Détection piques ---
        QList<Sprite*> m_piques = pLevel->getPiques();
        for(Sprite* pPique : m_piques) {
            if(item == pPique) {
                deadThisTick = true;
                break;
            }
        }

        // --- Détection du finish point ---
        // Après avoir chargé le niveau
        Sprite* pFinishDoor = pLevel->getFinishDoor();
        if(pFinishDoor) {
            pFinishDoor->setEmitSignalEndOfAnimationEnabled(true);
            connect(pFinishDoor, &Sprite::animationFinished,
                    this, &GameCore::onEndAnimationFinished,
                    Qt::UniqueConnection);
        }

        if (item == pFinishDoor && m_etatPersonnage != WIN) {
            startScreenShake(200);
            m_pPersonnage->hide();
            pLevel->animationEnd(m_pScene);
            m_etatPersonnage = WIN;
        }


        if(deadThisTick) {
            m_etatPersonnage = DEAD;
            break;
        }

        // --- Collisions normales (sol, plafond, murs) ---
        // Dessus
        if(perso.bottom() >= obj.top() && perso.bottom() <= obj.top() + 20 && m_velocityY > 0){
            m_pPersonnage->setY(obj.top() - perso.height());
            m_velocityY = 0;
            m_isJumping = false;
            onSurface = true;
        }
        // Dessous
        else if(perso.top() <= obj.bottom() && perso.top() >= obj.bottom() - 20 && m_velocityY < 0){
            m_pPersonnage->setY(obj.bottom());
            m_velocityY = 0;
        }
        // Gauche
        if(perso.left() <= obj.right() && perso.right() > obj.right() && perso.bottom() > obj.top()+2 && perso.top() < obj.bottom()-2){
            m_pPersonnage->setX(obj.right());
        }
        // Droite
        else if(perso.right() >= obj.left() && perso.left() < obj.left() && perso.bottom() > obj.top()+2 && perso.top() < obj.bottom()-2){
            m_pPersonnage->setX(obj.left() - perso.width());
        }
    }

    if (m_etatPersonnage == RUNNING) {
        QRectF playerRect = m_pPersonnage->sceneBoundingRect();
        QList<Trigger*> triggers = pLevel->getTriggers();

        for (Trigger* trigger : triggers) {
            trigger->checkTrigger(playerRect);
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

    if (m_etatPersonnage == DEAD) {
        displayInformation("Appuyez sur espace pour recommencer");
        m_pPersonnage->hide();
        QPointF centerPersonnage(m_pPersonnage->x() + m_pPersonnage->width()/2,
                   m_pPersonnage->y() + m_pPersonnage->height()/2);
        createExplosion(centerPersonnage);
        m_pPersonnage->removeTickHandler();
        //resetLevel();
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

void GameCore::playAnimation(Sprite* s, const QStringList& frames) {
    s->clearAnimationFrames();
    for (const QString& frame : frames)
        s->addAnimationFrame(GameFramework::imagesPath() + frame);
    s->startAnimation(100);
}


void GameCore::resetLevel() {
    // Nettoyer le niveau actuel
    pLevel->clear(m_pScene);
    clearInformation();

    // Réinitialiser les variables physiques
    m_velocityY = 0;
    m_isJumping = false;
    m_personnageDirection = 0;
    m_lastDirection = 0;
    m_etatPersonnage = RUNNING;

    // Recréer le personnage
    if (m_pPersonnage) {
        m_pScene->removeSpriteFromScene(m_pPersonnage);
        delete m_pPersonnage;
    }

    m_pPersonnage = new Sprite(GameFramework::imagesPath() + "pathOfPain/static/Face.png");
    m_pPersonnage->setScale(1.3);
    m_pScene->addSpriteToScene(m_pPersonnage);

    // Recharger le niveau
    pLevel->load(m_pScene, m_pPersonnage, levelActuel);
}


//! Affiche une explosion à la position donnée.
//! Cette méthode démontre comment créer un sprite qui affiche une animation et
//! qui se détruit automatiquement dès que l'animation est terminée.
//! \param pos Position de l'explosion.
void GameCore::createExplosion(QPointF pos) {
    Sprite* pExplosion = new Sprite();
    for (int imageNumber = 1; imageNumber <= 7; imageNumber++) {
        pExplosion->addAnimationFrame(GameFramework::imagesPath() +
        QString("pathOfPain/mort/mort_%1.png").arg(imageNumber));
    }
    pExplosion->setAnimationSpeed(50);
    pExplosion->setOffset(-pExplosion->width()/2, -pExplosion->height()/2);
    pExplosion->setPos(pos);
    // Faire en sorte qu'à la fin de l'animation, le sprite est automatiquement détruit.
    pExplosion->setEmitSignalEndOfAnimationEnabled(true);
    connect(pExplosion, &Sprite::animationFinished, pExplosion, &Sprite::deleteLater);
    // Démarrage de l'animation
    m_pScene->addSpriteToScene(pExplosion);
    pExplosion->startAnimation();
}


//! Affiche le message d'information donné au centre de l'espace de jeu.
//! Si un message est déjà affiché, il est remplacé par ce nouveau message.
//! \param rMessage Message à afficher.
void GameCore::displayInformation(const QString& rMessage) {
    clearInformation();
    // Affichage du message en gras
    QGraphicsSimpleTextItem* pText = m_pScene->createText(QPointF(0,0),
    rMessage,
   50,
   Qt::black);
    QFont boldFont = pText->font();
    boldFont.setBold(true);
    pText->setFont(boldFont);
    // Centrage du texte
    pText->setPos((m_pScene->width() - pText->boundingRect().width()) / 2,75);
    m_pDisplayedInformation = pText;
}

//! Efface le message d'information.
void GameCore::clearInformation() {
    if (m_pDisplayedInformation != nullptr) {
        delete m_pDisplayedInformation;
        m_pDisplayedInformation = nullptr;
    }
}

//! Fais trembler l'écran
//! @param durationMs La durée du tremblement
void GameCore::startScreenShake(int durationMs) {
    m_screenShake = true;
    m_shakeTime = durationMs;
    m_windowOrigin = m_pGameCanvas->gameView()->pos();;
}

//! Change de level
void GameCore::onEndAnimationFinished() {
    levelActuel++;
    // Appelle resetLevel après 50ms pour laisser le signal se terminer proprement
    QTimer::singleShot(1, this, &GameCore::resetLevel);
}


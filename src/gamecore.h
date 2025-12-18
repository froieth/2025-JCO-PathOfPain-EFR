/**
\file
  \brief    Déclaration de la classe GameCore.
  \author   JCO
  \date     septembre 2018
*/
#ifndef GAMECORE_H
#define GAMECORE_H

#include <QObject>
#include <QPointF>
#include "level.h"
#include "sprite.h"


class GameCanvas;
class GameScene;

//! \brief Classe qui gère la logique du jeu.
//!
//! Dans son état actuel, cette classe crée une scène vide, délimite
//! sa surface avec une ligne blanche puis démarre la cadence du jeu.
class GameCore : public QObject
{
    Q_OBJECT
public:
    explicit GameCore(GameCanvas* pGameCanvas, QObject *parent = nullptr);
    ~GameCore() override;

    void keyPressed(int key);
    void keyReleased(int key);

    void mouseMoved(QPointF newMousePosition);
    void mouseButtonPressed(QPointF mousePosition, Qt::MouseButtons buttons);
    void mouseButtonReleased(QPointF mousePosition, Qt::MouseButtons buttons);
    void loadLevel();
    void playAnimation(Sprite* s, const QStringList& frames);
    void resetLevel();
    void createExplosion(QPointF pos);
    void displayInformation(const QString& rMessage);
    void clearInformation();
    void startScreenShake(int durationMs);

    void tick(long long elapsedTimeInMilliseconds);

    signals:
        void notifyMouseMoved(QPointF newMousePosition);
    void notifyMouseButtonPressed(QPointF mousePosition, Qt::MouseButtons buttons);
    void notifyMouseButtonReleased(QPointF mousePosition, Qt::MouseButtons buttons);
    void notifyKeyPressed(int key);
    void notifyKeyReleased(int key);


private:
    int levelActuel = 1;

    enum EtatPersonnage {
        RUNNING,
        DEAD,
        WIN
    };

    GameCanvas* m_pGameCanvas = nullptr;
    GameScene* m_pScene = nullptr;

    Sprite * m_pPersonnage = nullptr;
    int m_personnageDirection = 0;
    double m_velocityY = 0;// Vitesse verticale
    const double GRAVITY = 2000.0;// Acceleration vers le bas
    const double JUMP_FORCE = 600.0;// Vitesse initiale du saut
    bool m_isJumping = false;// Indique si le personnage est entrain de sauter
    EtatPersonnage m_etatPersonnage = RUNNING;
    level* pLevel = nullptr;

    QGraphicsItem* m_pDisplayedInformation = nullptr;

    QStringList m_animIdle;
    QStringList m_animRight;
    QStringList m_animLeft;
    int m_lastDirection = 0; // -1 gauche, 1 droite, 0 idle

    // Pour faire trembler l'écran
    bool m_screenShake = false;
    int m_shakeTime = 0;
    QPoint m_windowOrigin;


private slots:
    void onEndAnimationFinished();
};


#endif // GAMECORE_H

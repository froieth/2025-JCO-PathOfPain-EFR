/**
  \file
  \brief    Déclaration de la classe gamecore.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#ifndef GAMECORE_H
#define GAMECORE_H

#include <QFontDatabase>
#include <qgraphicseffect.h>
#include <QObject>
#include <QPointF>
#include <QSoundEffect>
#include <QMediaPlayer>
#include <QPropertyAnimation>

#include "startmenu.h"
#include "gamemenu.h"
#include "level.h"
#include "resources.h"
#include "sprite.h"
#include "statistiques.h"


class GameCanvas;
class GameScene;

/**
 * @brief Classe qui gère la logique du jeu.
 */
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
    void playAnimation(Sprite* s, const QStringList& frames, int frameDuration);
    void resetLevel();
    void createExplosion(QPointF pos);
    void displayInformation(const QString& rMessage);
    void displayInformationAnimation(const QString &fullText);
    void clearInformation();
    void startScreenShake(int durationMs);
    void fadeToNextLevel();
    int getNbreLevel();
    void showEndCredits();

    void tick(long long elapsedTimeInMilliseconds);

    signals:
        void notifyMouseMoved(QPointF newMousePosition);
    void notifyMouseButtonPressed(QPointF mousePosition, Qt::MouseButtons buttons);
    void notifyMouseButtonReleased(QPointF mousePosition, Qt::MouseButtons buttons);
    void notifyKeyPressed(int key);
    void notifyKeyReleased(int key);


private:
    QString game_version = "1.0";
    QDate date_modif = QDate(2026, 03, 26);
    QString m_currentAnimatedText;
    QString m_fullAnimatedText;

    GameMenu* m_pGameMenu;
    StartMenu* m_pStartMenu = nullptr;

    bool cheatModEnabled = false;

    int levelActuel = 1;
    int secretLevel = 999;
    bool enabledToPassLevel = false;

    enum EtatPersonnage {
        START,
        RUNNING,
        DEAD,
        WIN,
        END,
        PAUSE
    };

    GameCanvas* m_pGameCanvas = nullptr;
    GameScene* m_pScene = nullptr;

    Sprite * m_pPersonnage = nullptr;
    int m_personnageDirection = 0;
    double m_velocityY = 0;// Vitesse axe y
    const double GRAVITY = 2000.0;// Acceleration vers le bas
    const double JUMP_FORCE = 600.0;// Vitesse de base du saut
    bool m_isJumping = false;// Indique si le personnage est entrain de sauter
    EtatPersonnage m_etatPersonnage = START;
    level* pLevel = nullptr;
    boss cBoss;

    QGraphicsItem* m_pDisplayedInformation = nullptr;

    QStringList m_animIdleRight;
    QStringList m_animIdleLeft;
    QStringList m_animRight;
    QStringList m_animLeft;
    int m_lastDirection = 0; // -1 gauche, 1 droite, 0 statique

    // Animation
    bool m_screenShake = false;
    bool m_screenShakeFloor = false;
    int m_shakeTime = 0;
    QPoint m_windowOrigin;
    QGraphicsRectItem* m_pFadeRect = nullptr;
    QGraphicsOpacityEffect* m_pFadeEffect = nullptr;
    QPropertyAnimation* m_pFadeAnimation = nullptr;
    bool bossAnimationChanged = false;

    // Police personnalisé
    int id = QFontDatabase::addApplicationFont(GameFramework::fontsPath() + "PixelArmy.ttf");
    QString PixelArmy = QFontDatabase::applicationFontFamilies(id).at(0);
    int id2 = QFontDatabase::addApplicationFont(GameFramework::fontsPath() + "Pixellari.ttf");
    QString Pixellari = QFontDatabase::applicationFontFamilies(id2).at(0);

    // Sons
    QMediaPlayer* m_musicBackground = nullptr;
    QMediaPlayer* m_musicBackgroundBossFight = nullptr;
    bool isBossFightMusicPlaying = false;
    QMediaPlayer* m_musicBackgroundCredits = nullptr;
    QSoundEffect* m_soundDeath = nullptr;
    QSoundEffect* m_soundJump = nullptr;
    QSoundEffect* m_soundWin = nullptr;
    bool m_deathSoundPlayed = false;

    // Statistiques
    statistiques* m_stats;

    // Crédits
    QGraphicsTextItem* m_pEndCredits = nullptr;
    QGraphicsRectItem* m_pEndBackdrop = nullptr;
    bool m_isTransitioning = false;

private slots:
    void onPlayBossFightMusic();
    void onResumeGame();
    void onRestartLevel();
    void onQuitGame();
    void onChangeLevel();
};


#endif // GAMECORE_H

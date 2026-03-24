/**
  Fichier qui contient toute la logique du jeu.

  @author   Ethan Froidevaux
  @date     Décemebre 2025
 */
#include "gamecore.h"
#include <QPropertyAnimation>
#include <cmath>
#include <QApplication>
#include <QDebug>
#include <QSettings>
#include <QSoundEffect>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QKeyEvent>

#include "gamescene.h"
#include "gamecanvas.h"
#include "gameview.h"
#include "resources.h"
#include "utilities.h"
#include "level.h"
#include "levelloader.h"
#include "statistiques.h"
#include "QShortcut"

// TODO : supprimer la progression du joueur
// TODO : ajouter un menu de départ et lancer le timer quand l'utilisateur press pour commencer la partie
// TODO : faire un cheat mode ou on ne peut pas mourir
const int SCENE_WIDTH = 1400; // De base c'est 1280
const int SCENE_HEIGHT = 860; // De base c'est 720
const int PERSONNAGE_SPEED = 400;

//! Initialise le contrôleur de jeu.
//! \param pGameCanvas  GameCanvas pour lequel cet objet travaille.
//! \param pParent      Pointeur sur le parent (afin d'obtenir une destruction automatique de cet objet).
GameCore::GameCore(GameCanvas *pGameCanvas, QObject *pParent) : QObject(pParent) {
    // Raccourcis secret pour passer au level suivant (Ctrl + Maj + P)
    QShortcut* m_secretShortcut;
    m_secretShortcut = new QShortcut(
        QKeySequence("Ctrl+Shift+P"),
        this
    );

    m_secretShortcut->setContext(Qt::ApplicationShortcut);
    connect(m_secretShortcut, &QShortcut::activated, this, [this]() {
        if (m_etatPersonnage != PAUSE && m_etatPersonnage != END) {
            m_stats->levelComplete(levelActuel);
            levelActuel++;
            resetLevel();
        }
    });

    // Raccourcis secret pour activer le cheat mode
    QShortcut* m_cheatModShortcut;
    m_cheatModShortcut = new QShortcut(
        QKeySequence("Ctrl+Shift+C"),
        this
    );

    m_cheatModShortcut->setContext(Qt::ApplicationShortcut);
    connect(m_cheatModShortcut, &QShortcut::activated, this, [this]() {
        cheatModEnabled = !cheatModEnabled;
        if (cheatModEnabled) {
            displayInformation("Cheat mode active");
        } else {
            resetLevel();
            displayInformation("Cheat mode desactive");
        }
    });

    // musique de fond en boucle
    m_musicBackground = new QMediaPlayer(this);
    QAudioOutput *audioOutput = new QAudioOutput(this);
    m_musicBackground->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.4);

    m_musicBackground->setSource(QUrl::fromLocalFile(
        GameFramework::soundsPath() + "pathOfPain/background.mp3"
    ));

    connect(m_musicBackground, &QMediaPlayer::mediaStatusChanged,
            this, [=](QMediaPlayer::MediaStatus status) {
                if (status == QMediaPlayer::EndOfMedia) {
                    m_musicBackground->setPosition(0);
                    m_musicBackground->play();
                }
            });

    m_musicBackground->play();

    // musique de fond pour le level des boss
    m_musicBackgroundBossFight = new QMediaPlayer(this);
    QAudioOutput *audioOutput2 = new QAudioOutput(this);
    m_musicBackgroundBossFight->setAudioOutput(audioOutput2);
    audioOutput2->setVolume(0.8);

    m_musicBackgroundBossFight->setSource(QUrl::fromLocalFile(
        GameFramework::soundsPath() + "pathOfPain/boss-fight.mp3"
    ));

    connect(m_musicBackgroundBossFight, &QMediaPlayer::mediaStatusChanged,
            this, [=](QMediaPlayer::MediaStatus status) {
                if (status == QMediaPlayer::EndOfMedia) {
                    m_musicBackgroundBossFight->setPosition(0);
                    m_musicBackgroundBossFight->play();
                }
            });


    // musique de fond en pour les crédits
    m_musicBackgroundCredits = new QMediaPlayer(this);
    QAudioOutput *audioOutput3 = new QAudioOutput(this);
    m_musicBackgroundCredits->setAudioOutput(audioOutput3);
    audioOutput3->setVolume(1);

    m_musicBackgroundCredits->setSource(QUrl::fromLocalFile(
        GameFramework::soundsPath() + "pathOfPain/credits.mp3"
    ));

    connect(m_musicBackgroundCredits, &QMediaPlayer::mediaStatusChanged,
            this, [=](QMediaPlayer::MediaStatus status) {
                if (status == QMediaPlayer::EndOfMedia) {
                    m_musicBackgroundCredits->setPosition(0);
                    m_musicBackgroundCredits->play();
                }
            });

    // son de mort
    m_soundDeath = new QSoundEffect(this);
    m_soundDeath->setSource(QUrl::fromLocalFile(
        GameFramework::soundsPath() + "pathOfPain/death.wav"
    ));
    m_soundDeath->setVolume(0.8f);

    // son de saut
    m_soundJump = new QSoundEffect(this);
    m_soundJump->setSource(QUrl::fromLocalFile(
        GameFramework::soundsPath() + "pathOfPain/jump.wav"
    ));
    m_soundJump->setVolume(0.8f);

    // son quand on arrive au finishpoint
    m_soundWin = new QSoundEffect(this);
    m_soundWin->setSource(QUrl::fromLocalFile(
        GameFramework::soundsPath() + "pathOfPain/win.wav"
    ));
    m_soundWin->setVolume(3);

    // Animation static
    m_animIdleRight = {
        "pathOfPain/static/static_1.png",
        "pathOfPain/static/static_2.png",
        "pathOfPain/static/static_3.png",
        "pathOfPain/static/static_2.png",
        "pathOfPain/static/static_1.png",
    };

    m_animIdleLeft = {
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

    // Accès au canvas
    m_pGameCanvas = pGameCanvas;

    // Créé la scène de base
    m_pScene = pGameCanvas->createScene(0, 0, SCENE_WIDTH, SCENE_HEIGHT);
    pGameCanvas->setCurrentScene(m_pScene);

    // Sprite du personnage
    Sprite *pPersonnage = new Sprite(GameFramework::imagesPath() + "pathOfPain/static/Face.png");
    pPersonnage->setScale(1.3);
    m_pScene->addSpriteToScene(pPersonnage);
    m_pPersonnage = pPersonnage;

    // Créer les statistiques
    m_stats = new statistiques(this->getNbreLevel());

    // Créer le menu
    m_pGameMenu = new GameMenu(m_pScene, getNbreLevel(), m_stats, this);

    // Créer le level
    pLevel = new level();

    // Rectangle de fade (invisible au début)
    m_pFadeRect = m_pScene->addRect(0, 0, SCENE_WIDTH + 100, SCENE_HEIGHT + 100, QPen(Qt::NoPen), QBrush(Qt::black));
    m_pFadeEffect = new QGraphicsOpacityEffect(this);
    m_pFadeRect->setGraphicsEffect(m_pFadeEffect);
    m_pFadeEffect->setOpacity(0);
    m_pFadeRect->setZValue(9999);

    // Connecter les signaux
    connect(pLevel, &level::playBossFightMusic, this, &GameCore::onPlayBossFightMusic);
    connect(m_pGameMenu, &GameMenu::resumeGame, this, &GameCore::onResumeGame);
    connect(m_pGameMenu, &GameMenu::restartLevel, this, &GameCore::onRestartLevel);
    connect(m_pGameMenu, &GameMenu::quitGame, this, &GameCore::onQuitGame);
    connect(m_pGameMenu, &GameMenu::changeLevel, this, &GameCore::onChangeLevel);

    // Démarre le tick pour que les animations qui en dépendent fonctionnent correctement.
    m_pGameCanvas->startTick();
    resetLevel(); // Corrige le bug des trigger qui ne fonctionne pas dès qu'on lance
    m_stats->startTimer();
}

//! Destructeur de GameCore : efface les scènes
GameCore::~GameCore() {
    delete m_pScene;
    m_pScene = nullptr;
}

//! Traite la pression d'une touche.
//! \param key Numéro de la touche (voir les constantes Qt)
void GameCore::keyPressed(int key) {
    emit notifyKeyPressed(key);
    // Gérer les crédits
    if (m_etatPersonnage == END) {
        if (key == Qt::Key_Space) {
            m_stats->reset();
            levelActuel = 0;
            fadeToNextLevel();
            m_musicBackground->play();
            m_musicBackgroundCredits->stop();
            return;
        }

        if (key == Qt::Key_Y) {
            levelActuel = secretLevel - 1;
            fadeToNextLevel();
            m_musicBackground->play();
            m_musicBackgroundCredits->stop();
            return;
        }

    } else if (key == Qt::Key_Escape) {
        if (m_etatPersonnage == PAUSE) {
            onResumeGame();
            return;
        }
            m_etatPersonnage = PAUSE;
            m_pGameMenu->show();
            pLevel->pauseTimers();
            return;

    }
    // Si le jeu est en pause, transmettre les touches au menu
    else if (m_etatPersonnage == PAUSE) {
        m_pGameMenu->handleKeyPress(key);
        return;
    } else {

        switch (key) {
            case Qt::Key_A:
            case Qt::Key_Left:
                if (!pLevel->inversed) {
                    m_personnageDirection = -1;
                } else {
                    m_personnageDirection = 1;
                }
                break;
            case Qt::Key_D:
            case Qt::Key_Right:
                if (!pLevel->inversed) {
                    m_personnageDirection = 1;
                } else {
                    m_personnageDirection = -1;
                }
                break;
            case Qt::Key_W:
            case Qt::Key_Up:
                // Si bug quand on saute → augmenté m_velocityY ici
                if (!m_isJumping && m_velocityY < 100) {
                    m_soundJump->play();
                    m_velocityY = -JUMP_FORCE;
                    m_isJumping = true;
                }
                break;
        }
    }
}

//! Traite le relâchement d'une touche.
//! \param key Numéro de la touche (voir les constantes Qt)
void GameCore::keyReleased(int key) {
    if (m_etatPersonnage != END) {
        emit notifyKeyReleased(key);
        if (key == Qt::Key_Left && m_personnageDirection == -1 || key == Qt::Key_A && m_personnageDirection == -1) {
            m_personnageDirection = 0;
        } else if (key == Qt::Key_Right && m_personnageDirection == 1 || key == Qt::Key_D && m_personnageDirection == 1) {
            m_personnageDirection = 0;
        } else if (key == Qt::Key_Space) {
            if (m_etatPersonnage == DEAD) {
                m_stats->nbreMort++;
                resetLevel();
            }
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

    if (levelActuel > getNbreLevel() && levelActuel != secretLevel) {
        if (m_etatPersonnage != END) {
            m_stats->stopTimer();
            m_etatPersonnage = END;
            showEndCredits();
        }
        return;
    }

    if (m_etatPersonnage == END) {
        return;  // Ne rien faire si on est dans les crédits
    }

    // Si le jeu est en pause on sort directement du tick
    if (m_etatPersonnage == PAUSE) {
        return;
    }

    // Si le personnage est mort on sort directement du tick
    QList<Sprite *> m_bosses = pLevel->getBosses();
    if (m_etatPersonnage == DEAD) {
        if (!bossAnimationChanged) {
            for (int i = 0; i < m_bosses.size(); i++) {
                cBoss.changeBossAnimation(m_bosses[i], 150, boss::BossAnimation::DANCE);
            }
            bossAnimationChanged = true;
        }
        return;
    }

    double dt = elapsedTimeInMilliseconds / 1000.0;

    //  mouvement horizontale
    double personnageMovement =
            m_personnageDirection * PERSONNAGE_SPEED * dt;
    m_pPersonnage->setX(m_pPersonnage->x() + personnageMovement);

    if (m_pPersonnage->right() > m_pScene->width())
        m_pPersonnage->setX(m_pScene->width() - m_pPersonnage->width());
    else if (m_pPersonnage->left() < 0)
        m_pPersonnage->setX(0);


    // Gravité et saut
    m_velocityY += GRAVITY * dt;
    m_pPersonnage->setY(m_pPersonnage->y() + m_velocityY * dt);


    // Changement d'animation du personnage
    if (m_personnageDirection == 1 && m_lastDirection != 1) {
        // Marche à droite
        playAnimation(m_pPersonnage, m_animRight, 100);
        m_lastDirection = 1;
    } else if (m_personnageDirection == -1 && m_lastDirection != -1) {
        // Marche à gauche
        playAnimation(m_pPersonnage, m_animLeft, 100);
        m_lastDirection = -1;
    } else if (m_personnageDirection == 0 && m_lastDirection == 1) {
        // Statique à droite
        playAnimation(m_pPersonnage, m_animIdleRight, 150);
        m_lastDirection = 0;
    } else if (m_personnageDirection == 0 && m_lastDirection == -1) {
        // Statique à gauche
        playAnimation(m_pPersonnage, m_animIdleLeft, 150);
        m_lastDirection = 0;
    }

    // mouvement des sols qui bouges
    pLevel->updateMovingFloor();
    // mouvement des platformes qui bouges
    pLevel->updateMovingPlatforms();
    // mouvement des bosses qui bouges
    pLevel->updateMovingBosses();

    // Collision avec les surface
    QList<QGraphicsItem *> collisions = m_pPersonnage->collidingItems();

    bool onSurface = false;
    bool deadThisTick = false;


    double oldY = m_pPersonnage->y();
    for (QGraphicsItem *item: collisions) {
        if (!item) continue;

        QRectF perso = m_pPersonnage->sceneBoundingRect();
        QRectF obj = item->sceneBoundingRect();

        // Détection des piques
        QList<Sprite *> m_traps = pLevel->getTraps();
        for (Sprite *pTrap: m_traps) {
            if (item == pTrap) {
                deadThisTick = true;
                break;
            }
        }

        // Détection des boss
        for (Sprite *pBoss: m_bosses) {
            if (item == pBoss) {
                deadThisTick = true;
                break;
            }
        }

        // Détection du finish point
        Sprite *pFinishDoor = pLevel->getFinishDoor();
        if (pFinishDoor) {
            pFinishDoor->setEmitSignalEndOfAnimationEnabled(true);
            connect(pFinishDoor, &Sprite::animationFinished,
                    this, &GameCore::fadeToNextLevel,
                    Qt::UniqueConnection);
        }

        if (item == pFinishDoor && m_etatPersonnage != WIN && enabledToPassLevel) {
            m_soundWin->play();
            startScreenShake(200);
            m_pPersonnage->hide();
            pLevel->animationEnd(m_pScene);
            m_etatPersonnage = WIN;
            break;
        }

        // Détection de la clé de sortie
        Sprite *pFinishKey = pLevel->getFinishKey();
        if (item == pFinishKey) {
            pFinishKey->hide();
            pFinishKey->setEnabled(false);
            enabledToPassLevel = true;
            continue;
        }

        if (deadThisTick && !cheatModEnabled) {
            m_etatPersonnage = DEAD;
            break;
        }

        // Collisions
        // Gauche
        if (perso.left() <= obj.right() && perso.right() > obj.right() && perso.bottom() > obj.top() + 5 && perso.top() < obj.bottom() - 5) {
            m_pPersonnage->setX(obj.right());
        }
        // Droite
        else if (perso.right() >= obj.left() && perso.left() < obj.left() && perso.bottom() > obj.top() + 5 && perso.top() < obj.bottom() - 5) {
            m_pPersonnage->setX(obj.left() - perso.width());
        }
        // Dessus
        if (m_velocityY > 0 && oldY + perso.height() <= obj.top() + 25 && perso.bottom() >= obj.top() && perso.left() < obj.right() - 5 && perso.right() > obj.left() + 5) {
            m_pPersonnage->setY(obj.top() - perso.height());
            m_velocityY = 0;
            m_isJumping = false;
            onSurface = true;
        }
        // Dessous
        else if (perso.top() <= obj.bottom() && perso.top() >= obj.bottom() - 20 && m_velocityY < 0) {
            m_pPersonnage->setY(obj.bottom());
            m_velocityY = 0;
        }
    }

    // Détection sol de la scène
    if (m_pPersonnage->bottom() > SCENE_HEIGHT) {
        if (levelActuel == 1 && m_stats->nbreMort == 0) {
            resetLevel();
        } else {
            m_etatPersonnage = DEAD;
        }
    }

    // Détection des triggers
    if (m_etatPersonnage == RUNNING) {
        QRectF playerRect = m_pPersonnage->sceneBoundingRect();
        QList<Trigger *> triggers = pLevel->getTriggers();

        for (Trigger *trigger: triggers) {
            trigger->checkTrigger(playerRect);
        }
    }

    // sol de la scene
    double groundY = m_pScene->height() - m_pPersonnage->height();
    if (!onSurface && m_pPersonnage->y() > groundY) {
        m_pPersonnage->setY(groundY);
        m_velocityY = 0;
        m_isJumping = false;
    }

    // état du jeu à la mort du personnage
    if (m_etatPersonnage == DEAD) {
        if (!m_deathSoundPlayed) {
            m_soundDeath->play();
            m_deathSoundPlayed = true;
        }
        displayInformationAnimation("Appuyez sur \"espace\" pour recommencer");
        m_pPersonnage->hide();
        QPointF centerPersonnage(m_pPersonnage->x() + m_pPersonnage->width() / 2,
                                 m_pPersonnage->y() + m_pPersonnage->height() / 2);
        createExplosion(centerPersonnage);
        m_pPersonnage->removeTickHandler();
    }
}


//! La souris a été déplacée.
void GameCore::mouseMoved(QPointF newMousePosition) {
    emit notifyMouseMoved(newMousePosition);
}

//! Traite l'appui sur un bouton de la souris.
void GameCore::mouseButtonPressed(QPointF mousePosition, Qt::MouseButtons buttons) {
    emit notifyMouseButtonPressed(mousePosition, buttons);

    // Si en pause, gérer les clics du menu
    if (m_etatPersonnage == PAUSE) {
        m_pGameMenu->handleClick(mousePosition);
    }
}

//! Traite le relâchement d'un bouton de la souris.
void GameCore::mouseButtonReleased(QPointF mousePosition, Qt::MouseButtons buttons) {
    emit notifyMouseButtonReleased(mousePosition, buttons);
}

//! Permet de changer l'animation d'un sprite choisi
//! @param s Le sprite auquel on veut affecter l'animation
//! @param frames La liste des frames de l'animation
void GameCore::playAnimation(Sprite *s, const QStringList &frames, int frameDuration) {
    s->clearAnimationFrames();
    for (const QString &frame: frames)
        s->addAnimationFrame(GameFramework::imagesPath() + frame);
    s->startAnimation(frameDuration);
}

//! Permet de réinitialisé le level actif
void GameCore::resetLevel() {
    // Nettoie les crédits si ils existent
    if (m_pEndCredits) {
        m_pScene->removeItem(m_pEndCredits);
        delete m_pEndCredits;
        m_pEndCredits = nullptr;
    }
    if (m_pEndBackdrop) {
        m_pScene->removeItem(m_pEndBackdrop);
        delete m_pEndBackdrop;
        m_pEndBackdrop = nullptr;
    }

    // Nettoyer le niveau actuel
    pLevel->clear(m_pScene);
    clearInformation();
    enabledToPassLevel = false;
    m_deathSoundPlayed = false;
    bossAnimationChanged = false;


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

    // Réinitialise la musique de fond
    if (isBossFightMusicPlaying) {
        m_musicBackgroundBossFight->stop();
        m_musicBackground->play();
        isBossFightMusicPlaying = false;
    }

    m_pPersonnage = new Sprite(GameFramework::imagesPath() + "pathOfPain/static/Face.png");
    m_pPersonnage->setScale(1.3);
    m_pScene->addSpriteToScene(m_pPersonnage);

    if (levelActuel <= getNbreLevel() || levelActuel == secretLevel) {
        // Recharger le niveau
        pLevel->load(m_pScene, m_pPersonnage, levelActuel, getNbreLevel());
    }
}


//! Affiche une explosion à la position donnée.
//! \param pos Position de l'explosion.
void GameCore::createExplosion(QPointF pos) {
    Sprite *pExplosion = new Sprite();
    for (int imageNumber = 1; imageNumber <= 7; imageNumber++) {
        pExplosion->addAnimationFrame(GameFramework::imagesPath() +
                                      QString("pathOfPain/mort/mort_%1.png").arg(imageNumber));
    }
    pExplosion->setAnimationSpeed(50);
    pExplosion->setOffset(-pExplosion->width() / 2, -pExplosion->height() / 2);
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
void GameCore::displayInformation(const QString &rMessage) {
    clearInformation();


    // Affichage du message en gras
    QGraphicsSimpleTextItem *pText = m_pScene->createText(QPointF(0, 0),
                                                          rMessage,
                                                          0,
                                                          Qt::black);
    // Applique la police personnalisé
    QFont font(PixelArmy, 40);
    pText->setFont(font);

    // Centrage du texte
    pText->setPos((m_pScene->width() - pText->boundingRect().width()) / 2, 75);
    m_pDisplayedInformation = pText;
}

void GameCore::displayInformationAnimation(const QString &fullText) {
    clearInformation();

    m_currentAnimatedText.clear();
    m_fullAnimatedText = fullText;
    m_pDisplayedInformation = m_pScene->createText(QPointF(0, 0), "", 50, Qt::black);

    // Cast vers QGraphicsSimpleTextItem
    auto *pText = qgraphicsitem_cast<QGraphicsSimpleTextItem *>(m_pDisplayedInformation);
    if (!pText) {
        qWarning() << "Erreur : createText() n'a pas retourné un QGraphicsSimpleTextItem !";
        return;
    }

    // Charger la police si besoin
    QFont font(PixelArmy, 40);
    pText->setFont(font);


    // Timer pour écrire progressivement
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=]() {
        auto *pText = qgraphicsitem_cast<QGraphicsSimpleTextItem *>(m_pDisplayedInformation);
        if (!pText) return;

        if (m_currentAnimatedText.length() < m_fullAnimatedText.length()) {
            m_currentAnimatedText += m_fullAnimatedText[m_currentAnimatedText.length()];
            pText->setText(m_currentAnimatedText);

            // Recentrage dynamique
            pText->setPos(
                (m_pScene->width() - pText->boundingRect().width()) / 2,
                75
            );
        } else {
            timer->stop();
            timer->deleteLater();
        }
    });

    timer->start(40); // vitesse d’écriture (ms)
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

void GameCore::fadeToNextLevel() {
    if (!m_pFadeAnimation) {
        m_pFadeAnimation = new QPropertyAnimation(m_pFadeEffect, "opacity", this);
    }

    int duration = 800;
    m_pFadeAnimation->setDuration(duration);
    m_pFadeAnimation->setStartValue(0.0);
    m_pFadeAnimation->setKeyValueAt(0.5, 1.0);
    m_pFadeAnimation->setEndValue(0.0);

    // Changer de niveau au milieu du fade
    QTimer::singleShot(duration/2, this, [this]() {
        m_stats->levelComplete(levelActuel);
        levelActuel++;
        resetLevel();
    });

    m_pFadeAnimation->start();
}

//! Reprend le jeu
void GameCore::onResumeGame() {
    m_etatPersonnage = RUNNING;
    m_pGameMenu->hide();
    pLevel->resumeTimers();
}

//! Recommence le niveau
void GameCore::onRestartLevel() {
    m_pGameMenu->hide();
    resetLevel();
}

//! Quitte le jeu
void GameCore::onQuitGame() {
    QApplication::quit();
}

//! Change le niveau
void GameCore::onChangeLevel() {
    QString newLevel = m_pGameMenu->getNewLevel();

    if (newLevel != "" || !newLevel.isEmpty()) {
        m_pGameMenu->hide();
        levelActuel = newLevel.toInt();
        resetLevel();
    }
}


//! Calcule le nombre de level à partir des fichiers compris dans le dossier levels
//! @return le nombre de level
int GameCore::getNbreLevel() {
    // Calcule le nombre de level
    QDir dir("../levels");
    if (!dir.exists()) {
        qDebug() << "Dossier levels introuvable:" << dir.absolutePath();
    }
    // Prend uniquement en compte les fichiers nommé level_XX.txt
    QStringList filters;
    filters << "level_*.txt";
    QFileInfoList list = dir.entryInfoList(filters, QDir::Files);
    return list.size();
}

void GameCore::showEndCredits() {
    m_musicBackground->stop();
    m_musicBackgroundBossFight->stop();
    m_musicBackgroundCredits->play();
    // Fond noir
    QGraphicsRectItem* pBackdrop = m_pScene->addRect(
        0, 0, SCENE_WIDTH + 100, SCENE_HEIGHT + 100,
        QPen(Qt::NoPen),
        QBrush(Qt::black)
    );
    pBackdrop->setZValue(2000);
    m_pEndBackdrop = pBackdrop;

    // Conteneur pour tout le texte
    QGraphicsTextItem* pCredits = new QGraphicsTextItem();
    pCredits->setDefaultTextColor(Qt::white);
    QFont font(Pixellari, 40);
    pCredits->setFont(font);

    // Construire le texte avec tes stats
    QString creditsText;
    creditsText = "\n\n\n\n\t\t\tFélicitation vous avez fini le jeu,\n\t\t\t\t\tou peut-être pas...\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
    creditsText += "\t═════ STATISTIQUES DU JOUEUR ═════\n\n";
    creditsText += "\tTemps de jeu :\n";
    QList<int> time = m_stats->getTotalTime(m_stats->getTotalSeconds());
    creditsText += QString("\t - %1h %2min %3s\n\n")
                    .arg(time[0])
                    .arg(time[1])
                    .arg(time[2]);

    creditsText += "\tNombre de morts :\n";
    creditsText += QString("\t - %1\n\n\n\n").arg(m_stats->nbreMort);

    creditsText += "\t═══════════ CRÉDITS ═══════════\n\n";
    creditsText += "\tLe meilleur développeur :\n";
    creditsText += "\t - Froidevaux Ethan\n\n";

    creditsText += "\tProgrammation :\n";
    creditsText += "\t - Froidevaux Ethan\n\n";

    creditsText += "\tGame Design magnifique :\n";
    creditsText += "\t - Froidevaux Ethan\n\n";

    creditsText += "\tBêta-testeurs courageux :\n";
    creditsText += "\t - Bélet Aedan\n";
    creditsText += "\t - Fahrni Yoan\n";
    creditsText += "\t - Sprunger Chris\n\n";

    creditsText += "\tGraphismes parfait:\n";
    creditsText += "\t - Ressources libres de droit\n\n";

    creditsText += "\tMusiques et effets sonores :\n";
    creditsText += "\t - Ressources libres de droit\n\n";

    creditsText += "\tTechnologies utilisées :\n";
    creditsText += "\t - C++17\n";
    creditsText += "\t - Git\n";
    creditsText += "\t - Qt Framework\n";
    creditsText += "\t - CLion\n\n";

    creditsText += "\tOutils très professionnel de création :\n";
    creditsText += "\t - Paint\n";
    creditsText += "\t - Audacity\n\n";

    creditsText += "\tRemerciements :\n";
    creditsText += "\t - Merci à toutes les personnes qui ont contribué\n";
    creditsText += "\t\tau bon développement du jeu\n";
    creditsText += "\t - Et surtout merci à moi-même\n\n\n\n";

    creditsText += "\t════════ VERSION DU JEU ════════\n\n";
    creditsText += "\t Version : ";
    creditsText += QString("%1\n").arg(game_version);
    creditsText += "\t Niveau secret : Y\n";
    creditsText += "\t Date de publication : ";
    creditsText += QString("%1\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n").arg(date_modif.toString("dd-MM-yyyy"));
    creditsText += "\t\t\t\t\t Merci d'avoir joué\n\n"
                   "\t\t\tAppuiez sur espace pour continuer";

    pCredits->setPlainText(creditsText);
    pCredits->setTextWidth(SCENE_WIDTH - 100);
    pCredits->setZValue(2001);

    // Centrer horizontalement
    qreal textWidth = pCredits->boundingRect().width();
    pCredits->setPos((SCENE_WIDTH - textWidth) / 2, SCENE_HEIGHT);

    m_pScene->addItem(pCredits);
    m_pEndCredits = pCredits;

    // Animation de défilement
    QPropertyAnimation* pScrollAnimation = new QPropertyAnimation(pCredits, "pos", this);
    pScrollAnimation->setDuration(30000);
    pScrollAnimation->setStartValue(QPointF(pCredits->x(), SCENE_HEIGHT));
    pScrollAnimation->setEndValue(QPointF(pCredits->x(), -pCredits->boundingRect().height() + 500)); // Changer la valeur pour s'arreter au bon endroit
    pScrollAnimation->setEasingCurve(QEasingCurve::Linear);

    pScrollAnimation->start(QAbstractAnimation::DeleteWhenStopped);
}

void GameCore::onPlayBossFightMusic() {
    m_musicBackground->stop();
    m_musicBackgroundBossFight->play();
    isBossFightMusicPlaying = true;
}
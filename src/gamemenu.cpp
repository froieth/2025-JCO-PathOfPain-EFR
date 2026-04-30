/**
  \file
  \brief    Définition de la classe gamemenu.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#include "gamemenu.h"
#include <QBrush>
#include <QPen>
#include <QFont>
#include <QGraphicsColorizeEffect>
#include <QSoundEffect>
#include <QMediaPlayer>
#include "statistiques.h"

/**
 * @brief Permet de gérer le menu du jeu
 * @param scene Scene de base
 * @param nbreLevel Nombre de level total
 * @param m_stats Statistiques du joueur
 * @param parent Classe parente de cette classe
 */
GameMenu::GameMenu(GameScene *scene, int nbreLevel, statistiques* m_stats, QObject *parent)
    : QObject(parent)
      , m_pScene(scene)
      , nbreLVL(nbreLevel)
      , m_stats(m_stats)
      , m_isVisible(false)
      , m_selectedButtonIndex(0)
      , m_pBackground(nullptr)
      , m_pTitle(nullptr) {
    createMenuElements();
    hide();

    m_musicAlert = new QSoundEffect(this);
    m_musicAlert->setSource(QUrl::fromLocalFile(
        GameFramework::soundsPath() + "pathOfPain/nuclear-bomb-warning.wav"
    ));
    m_musicAlert->setVolume(0.2f);
}

GameMenu::~GameMenu() {
}

/**
 * @brief Créer les éléments du menu
 */
void GameMenu::createMenuElements() {
    // Fond semi-transparent
    m_pBackground = new QGraphicsRectItem(0, 0, m_pScene->width() + 150, m_pScene->height() + 150);
    m_pBackground->setBrush(QBrush(QColor(0, 0, 0, 180)));
    m_pBackground->setPen(Qt::NoPen);
    m_pBackground->setZValue(1000);
    m_pScene->addItem(m_pBackground);

    // Image de fond du menu
    m_pMenuImage = new QGraphicsPixmapItem();
    QPixmap menuPixmap(GameFramework::imagesPath() + "pathOfPain/menu/Face-normale.png");
    m_pMenuImage->setPixmap(menuPixmap.scaled(400, 400, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    m_pMenuImage->setZValue(1001); // Entre le fond noir (1000) et les boutons (1003)
    qreal imageX = (m_pScene->width() - m_pMenuImage->boundingRect().width()) / 2;
    qreal imageY = (m_pScene->height() - m_pMenuImage->boundingRect().height()) / 2;
    m_pMenuImage->setPos(imageX, imageY - 70);
    m_pScene->addItem(m_pMenuImage);

    // Titre du menu
    m_pTitle = new QGraphicsSimpleTextItem("PAUSE");
    QFont titleFont(PixelArmy, 60, QFont::Bold);
    m_pTitle->setFont(titleFont);
    m_pTitle->setBrush(QBrush(BUTTON_TEXT_COLOR));
    m_pTitle->setZValue(1002);
    qreal titleX = (m_pScene->width() - m_pTitle->boundingRect().width()) / 2;
    m_pTitle->setPos(titleX, 50);
    m_pScene->addItem(m_pTitle);

    // Dimensions des zones du menu
    const int SECTION_MARGIN = 50;
    const int SECTION_TOP = 150;
    const int LEFT_SECTION_WIDTH = 300;
    const int SPACE_BETWEEN = 30;

    // Bouton d'action
    QStringList actionTypes = {"resume", "restart", "quit"};
    QStringList actionIconsWhite = {
        "pathOfPain/menu/resume-white.png",
        "pathOfPain/menu/restart-white.png",
        "pathOfPain/menu/exit-white.png"
    };
    QStringList actionIconsBlack = {
        "pathOfPain/menu/resume-black.png",
        "pathOfPain/menu/restart-black.png",
        "pathOfPain/menu/exit-black.png",
    };

    qreal actionStartY = SECTION_TOP + 50;
    qreal leftCenterX = SECTION_MARGIN + LEFT_SECTION_WIDTH / 2;

    // Créer les bouttons d'action
    for (int i = 0; i < actionTypes.size(); i++) {
        MenuButton button;
        button.action = actionTypes[i];
        button.isEnabled = true;

        qreal buttonY = actionStartY + i * (ACTION_BUTTON_SIZE + BUTTON_SPACING);

        // Fond du bouton carré
        button.background = new QGraphicsRectItem(
            leftCenterX - ACTION_BUTTON_SIZE / 2,
            buttonY,
            ACTION_BUTTON_SIZE,
            ACTION_BUTTON_SIZE
        );
        button.background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR));
        button.background->setPen(QPen(BUTTON_TEXT_COLOR, 3));
        button.background->setZValue(1003);
        m_pScene->addItem(button.background);

        button.iconWhite = QPixmap(GameFramework::imagesPath() + actionIconsWhite[i]).scaled(
        ACTION_BUTTON_SIZE - 20,
        ACTION_BUTTON_SIZE - 20,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );
        button.iconBlack = QPixmap(GameFramework::imagesPath() + actionIconsBlack[i]).scaled(
            ACTION_BUTTON_SIZE - 20,
            ACTION_BUTTON_SIZE - 20,
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        );

        // Icône des buttons d'action
        button.icon = new QGraphicsPixmapItem();
        button.icon->setPixmap(button.iconWhite);  // Commencer avec blanc

        qreal iconX = leftCenterX - button.iconWhite.width() / 2;
        qreal iconY = buttonY + (ACTION_BUTTON_SIZE - button.iconWhite.height()) / 2;
        button.icon->setPos(iconX, iconY);

        button.icon->setZValue(1004);
        m_pScene->addItem(button.icon);

        button.text = nullptr;
        button.hitbox = button.background->sceneBoundingRect();
        m_buttons.append(button);
    }

    // Boutton des niveaux
    const int LEVELS_PER_ROW = 6;
    const int LEVEL_MARGIN = 20;

    qreal levelStartX = SECTION_MARGIN + LEFT_SECTION_WIDTH + SPACE_BETWEEN + LEVEL_MARGIN;
    qreal levelStartY = SECTION_TOP + 50;

    // Créer les bouttons des niveaux
    for (int i = 0; i < nbreLVL; i++) {
        MenuButton button;
        button.action = QString::number(i + 1);
        button.isLevelButton = true;
        if (m_stats->LVLatteint[i]) {
            button.isEnabled = true;
        } else {
            button.isEnabled = false;
        }

        int row = i / LEVELS_PER_ROW;
        int col = i % LEVELS_PER_ROW;

        qreal buttonX = levelStartX + col * (LEVEL_BUTTON_SIZE + BUTTON_SPACING);
        qreal buttonY = levelStartY + row * (LEVEL_BUTTON_SIZE + BUTTON_SPACING);

        // Fond du bouton carré
        button.background = new QGraphicsRectItem(
            buttonX,
            buttonY,
            LEVEL_BUTTON_SIZE,
            LEVEL_BUTTON_SIZE
        );

        button.background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR));
        button.background->setPen(QPen(BUTTON_TEXT_COLOR, 3));

        button.background->setZValue(1003);
        m_pScene->addItem(button.background);

        // Numéro du niveau au centre
        button.text = new QGraphicsSimpleTextItem(QString::number(i + 1));
        QFont levelFont(PixelArmy, 35, QFont::Bold);
        button.text->setFont(levelFont);
        button.text->setBrush(QBrush(BUTTON_TEXT_COLOR));
        button.text->setZValue(1004);

        qreal textX = buttonX + (LEVEL_BUTTON_SIZE - button.text->boundingRect().width()) / 2;
        qreal textY = buttonY + (LEVEL_BUTTON_SIZE - button.text->boundingRect().height()) / 2;
        button.text->setPos(textX, textY);
        m_pScene->addItem(button.text);

        // Pas d'icône pour les niveaux
        button.icon = nullptr;

        button.hitbox = button.background->sceneBoundingRect();
        m_buttons.append(button);
    }

    // Met à jour le boutton séléctionner
    updateButtonSelection(0);
}

/**
 * @brief Affiche le menu en jeu
 */
void GameMenu::show() {
    m_isVisible = true;
    m_selectedButtonIndex = 0;

    if (m_pBackground) m_pBackground->show();
    if (m_pTitle) m_pTitle->show();
    m_pMenuImage->show();

    // Vérifie si des niveaux ont été completés
    for (int i = 0; i < m_stats->LVLatteint.size(); i++) {
        if (m_stats->LVLatteint[i]) {
            m_buttons[i + 3].isEnabled = true;
        }
    }

    // Gère les bouttons qui sont activable ou non
    for (MenuButton &button: m_buttons) {
        if (!button.isEnabled) {
            button.background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR_DISABLED));
        } else {
            button.background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR));
        }

        button.background->show();

        if (button.text) {
            if (!button.isEnabled) {
                button.text->setBrush(QBrush(BUTTON_TEXT_COLOR_DISABLED));
            } else {
                button.text->setBrush(QBrush(BUTTON_TEXT_COLOR));
            }
            button.text->show();
        }

        if (button.icon) {
            button.icon->show();
        }
    }

    // Met à jour le boutton séléctionné
    updateButtonSelection(0);
}

/**
 * @brief Cache le menu du jeu
 */
void GameMenu::hide() {
    m_isVisible = false;

    // Cache les éléments du menu un par un
    if (m_pBackground) m_pBackground->hide();
    if (m_pTitle) m_pTitle->hide();
    if (m_pMenuImage) m_pMenuImage->hide();
    if (m_buttons[m_selectedButtonIndex].icon) m_buttons[m_selectedButtonIndex].icon->setPixmap(m_buttons[m_selectedButtonIndex].iconWhite);
    for (const MenuButton &button: m_buttons) {
        button.background->hide();
        if (button.text) button.text->hide();
        if (button.icon) button.icon->hide();
    }
    if (isMusicAlertPlaying) {
        m_musicAlert->stop();
        isMusicAlertPlaying = false;
    }
}

/**
 * @brief Met à jour le boutton séléctionné
 * @param direction Direction dans laquelle on bouge (avec les touches clavier)
 */
void GameMenu::updateButtonSelection(int direction) {
    // Désélectionner l'ancien bouton
    if (m_selectedButtonIndex >= 0 && m_selectedButtonIndex < m_buttons.size()) {
        if (m_buttons[m_selectedButtonIndex].isEnabled) {
            m_buttons[m_selectedButtonIndex].background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR));
        } else {
            m_buttons[m_selectedButtonIndex].background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR_DISABLED));
        }

        if (m_buttons[m_selectedButtonIndex].text) {
            if (m_buttons[m_selectedButtonIndex].isEnabled) {
                m_buttons[m_selectedButtonIndex].text->setBrush(QBrush(BUTTON_TEXT_COLOR));
            } else {
                m_buttons[m_selectedButtonIndex].text->setBrush(QBrush(BUTTON_TEXT_COLOR_DISABLED));
            }
        }

        // Remettre l'icône en blanc
        if (m_buttons[m_selectedButtonIndex].icon && !m_buttons[m_selectedButtonIndex].iconWhite.isNull()) {
            m_buttons[m_selectedButtonIndex].icon->setPixmap(m_buttons[m_selectedButtonIndex].iconWhite);
        }
    }

    // Changer la sélection
    m_selectedButtonIndex += direction;
    if (m_selectedButtonIndex < 0) m_selectedButtonIndex = m_buttons.size() - 1;
    if (m_selectedButtonIndex >= m_buttons.size()) m_selectedButtonIndex = 0;

    // Sélectionner le nouveau bouton
    if (m_buttons[m_selectedButtonIndex].isEnabled) {
        m_buttons[m_selectedButtonIndex].background->setBrush(QBrush(BUTTON_TEXT_COLOR));
    } else {
        m_buttons[m_selectedButtonIndex].background->setBrush(QBrush(BUTTON_TEXT_COLOR_DISABLED));
    }
    if (m_buttons[m_selectedButtonIndex].text) {
        if (m_buttons[m_selectedButtonIndex].isEnabled) {
            m_buttons[m_selectedButtonIndex].text->setBrush(QBrush(BUTTON_BACKGROUND_COLOR));
        } else {
            m_buttons[m_selectedButtonIndex].text->setBrush(QBrush(BUTTON_BACKGROUND_COLOR_DISABLED));
        }
    }

    // Mettre l'icône en noir
    if (m_buttons[m_selectedButtonIndex].icon && !m_buttons[m_selectedButtonIndex].iconBlack.isNull()) {
        m_buttons[m_selectedButtonIndex].icon->setPixmap(m_buttons[m_selectedButtonIndex].iconBlack);
    }

    // Changer l'image de fond selon le bouton sélectionné
    if (m_pMenuImage) {
        QString imagePath;
        if (m_buttons[m_selectedButtonIndex].action == "quit") {
            imagePath = GameFramework::imagesPath() + "pathOfPain/menu/Face-enervé";
            m_pMenuImage->setOpacity(1);
            m_pMenuImage->setZValue(1100);
            if (!isMusicAlertPlaying) {
                m_musicAlert->play();
                isMusicAlertPlaying = true;
            }
        } else {
            imagePath = GameFramework::imagesPath() + "pathOfPain/menu/Face-normale.png";
            m_pMenuImage->setOpacity(0.5);
            m_pMenuImage->setZValue(1001);
            if (isMusicAlertPlaying) {
                m_musicAlert->stop();
                isMusicAlertPlaying = false;
            }
        }
        QPixmap newPixmap(imagePath);
        m_pMenuImage->setPixmap(newPixmap.scaled(400, 400, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

/**
 * @brief Active le boutton séléctionné
 */
void GameMenu::activateSelectedButton() {
    if (m_selectedButtonIndex < 0 || m_selectedButtonIndex >= m_buttons.size()) {
        return;
    }

    QString action = m_buttons[m_selectedButtonIndex].action;

    // Emet le signal du boutton séléctionné
    if (action == "resume") {
        emit resumeGame();
    } else if (action == "restart") {
        emit restartLevel();
    } else if (action == "quit") {
        emit quitGame();
    } else if (m_buttons[m_selectedButtonIndex].isEnabled) {
        buttonChangeLevel = true;
        emit changeLevel();
    }
}

/**
 * @brief Ajoute le nouveau level aux levels accessible
 */
QString GameMenu::getNewLevel() {
    if (buttonChangeLevel) {
        buttonChangeLevel = false;
        return m_buttons[m_selectedButtonIndex].action;
    }
    return "";
}

/**
 * @brief Gère le clique de souris sur le menu
 * @param mousePos Position de la souris
 */
void GameMenu::handleClick(QPointF mousePos) {
    if (!m_isVisible) return;

    for (int i = 0; i < m_buttons.size(); i++) {
        if (m_buttons[i].hitbox.contains(mousePos)) {
            m_selectedButtonIndex = i;
            activateSelectedButton();
            break;
        }
    }
}

/**
 * @brief Gère les déplacements au clavier des boutton séléctionné
 * @param key Touche presser
 */
void GameMenu::handleKeyPress(int key) {
    if (!m_isVisible) return;

    // Change le boutton séléctionné en fonction des touches pressé
    switch (key) {
        case Qt::Key_Up:
        case Qt::Key_W:
            if (m_selectedButtonIndex >= 3) {
                if (m_selectedButtonIndex <= 8) {
                    updateButtonSelection(-15);
                } else {
                    updateButtonSelection(-6);
                }
            } else {
                switch (m_selectedButtonIndex) {
                case 0: updateButtonSelection(2); break;
                default: updateButtonSelection(-1); break;
                }
            }
            break;

        case Qt::Key_Down:
        case Qt::Key_S:
            if (m_selectedButtonIndex >= 3) {
                updateButtonSelection(6);
            } else {
                switch (m_selectedButtonIndex) {
                case 2: updateButtonSelection(-2); break;
                default: updateButtonSelection(1); break;
                }
            }
            break;

        case Qt::Key_Left:
        case Qt::Key_A:
            switch (m_selectedButtonIndex) {
            case 3: updateButtonSelection(-3); break;
            case 9: updateButtonSelection(-8); break;
            case 15: updateButtonSelection(-14); break;
            case 21: updateButtonSelection(-19); break;
            default: updateButtonSelection(-1); break;
            }
            break;

        case Qt::Key_Right:
        case Qt::Key_D:
            switch (m_selectedButtonIndex) {
                case 0: updateButtonSelection(3);break;
                case 1:updateButtonSelection(2);break;
                default:updateButtonSelection(1);
            }
            break;

        case Qt::Key_Return:
        case Qt::Key_Enter:
        case Qt::Key_Space:
            activateSelectedButton();
            break;

        case Qt::Key_Escape:
            emit resumeGame();
            break;
    }
}
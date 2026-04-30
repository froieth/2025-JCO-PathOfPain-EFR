/**
  \file
  \brief    Menu de démarrage du jeu.
  \author   Ethan Froidevaux
  \date     avril 2026
*/

#include "startmenu.h"
#include <QApplication>
#include <QFont>
#include <QBrush>
#include <QPen>

/**
 * @brief Constructeur du menu de démarrage
 * @param scene  Scene de base
 * @param parent Objet parent
 */
StartMenu::StartMenu(GameScene *scene, QObject *parent)
    : QObject(parent), m_pScene(scene)
{
    createElements();
    hide();
}

StartMenu::~StartMenu() {}

/**
 * @brief Crée tous les éléments du menu
 */
void StartMenu::createElements() {
    const qreal SW = m_pScene->width();
    const qreal SH = m_pScene->height();

    QPixmap bg(GameFramework::imagesPath() + "pathOfPain/menu/start_background.png");
    if (bg.isNull()) {
        // Fond noir si l'image est introuvable
        m_pFallbackBackground = m_pScene->addRect(
            0, 0, SW + 150, SH + 150,
            QPen(Qt::NoPen), QBrush(Qt::black)
        );
        m_pFallbackBackground->setZValue(2000);
    } else {
        bg = bg.scaled(SW + 150, SH + 150, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        m_pBackground = new QGraphicsPixmapItem(bg);
        m_pBackground->setZValue(2000);
        m_pScene->addItem(m_pBackground);
    }

    // Titre du menu
    m_pTitle = new QGraphicsSimpleTextItem("PATH OF PAIN");
    QFont titleFont(PixelArmy, 70, QFont::Bold);
    m_pTitle->setFont(titleFont);
    m_pTitle->setBrush(QBrush(BUTTON_TEXT_COLOR));
    m_pTitle->setZValue(2002);
    m_pTitle->setPos(
        (SW - m_pTitle->boundingRect().width()) / 2,
        SH * 0.15
    );
    m_pScene->addItem(m_pTitle);

    // Boutons
    QStringList actions      = { "start",             "quit"              };
    QStringList labelsText   = { "JOUER",             "QUITTER"           };
    QStringList iconsWhite   = { "pathOfPain/menu/resume-white.png",
                                  "pathOfPain/menu/exit-white.png"        };
    QStringList iconsBlack   = { "pathOfPain/menu/resume-black.png",
                                  "pathOfPain/menu/exit-black.png"        };

    // Hauteur des boutons
    qreal totalH = actions.size() * BUTTON_HEIGHT
                 + (actions.size() - 1) * BUTTON_SPACING;
    qreal startY = (SH - totalH) / 2 + SH * 0.08; // légèrement sous le centre

    for (int i = 0; i < actions.size(); i++) {
        MenuButton btn;
        btn.action = actions[i];

        qreal bx = (SW - BUTTON_WIDTH) / 2;
        qreal by = startY + i * (BUTTON_HEIGHT + BUTTON_SPACING);

        // Fond du bouton
        btn.background = new QGraphicsRectItem(bx, by, BUTTON_WIDTH, BUTTON_HEIGHT);
        btn.background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR));
        btn.background->setPen(QPen(BUTTON_TEXT_COLOR, 3));
        btn.background->setZValue(2003);
        m_pScene->addItem(btn.background);

        // Icônes des boutons
        const int ICON_SIZE = BUTTON_HEIGHT - 16;
        btn.iconWhite = QPixmap(GameFramework::imagesPath() + iconsWhite[i])
                        .scaled(ICON_SIZE, ICON_SIZE, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        btn.iconBlack = QPixmap(GameFramework::imagesPath() + iconsBlack[i])
                        .scaled(ICON_SIZE, ICON_SIZE, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        btn.iconWhiteItem = new QGraphicsPixmapItem(btn.iconWhite);
        btn.iconWhiteItem->setPos(bx + 16,
                                  by + (BUTTON_HEIGHT - btn.iconWhite.height()) / 2);
        btn.iconWhiteItem->setZValue(2005);
        m_pScene->addItem(btn.iconWhiteItem);

        btn.iconBlackItem = new QGraphicsPixmapItem(btn.iconBlack);
        btn.iconBlackItem->setPos(bx + 16,
                                  by + (BUTTON_HEIGHT - btn.iconBlack.height()) / 2);
        btn.iconBlackItem->setZValue(2005);
        btn.iconBlackItem->hide();
        m_pScene->addItem(btn.iconBlackItem);

        // Texte centré verticalement dans le bouton
        btn.text = new QGraphicsSimpleTextItem(labelsText[i]);
        QFont btnFont(PixelArmy, 28, QFont::Bold);
        btn.text->setFont(btnFont);
        btn.text->setBrush(QBrush(BUTTON_TEXT_COLOR));
        btn.text->setZValue(2004);

        // Centrage horizontal du texte
        qreal textX = bx + BUTTON_WIDTH / 2
                      - btn.text->boundingRect().width() / 2
                      + ICON_SIZE / 2;
        qreal textY = by + (BUTTON_HEIGHT - btn.text->boundingRect().height()) / 2;
        btn.text->setPos(textX, textY);
        m_pScene->addItem(btn.text);

        btn.hitbox = btn.background->sceneBoundingRect();
        m_buttons.append(btn);
    }

    // Sélectionner le premier bouton par défaut
    updateSelection(0);
}

/**
 * @brief Affiche le menu de démarrage
 */
void StartMenu::show() {
    m_isVisible = true;
    m_selectedIndex = 0;

    if (m_pBackground) m_pBackground->show();
    if (m_pFallbackBackground) m_pFallbackBackground->show();
    if (m_pTitle)      m_pTitle->show();

    for (MenuButton &btn : m_buttons) {
        btn.background->show();
        btn.text->show();
        btn.iconWhiteItem->show();
    }

    updateSelection(0);
}

/**
 * @brief Cache le menu de démarrage
 */
void StartMenu::hide() {
    m_isVisible = false;

    // Cache les différents éléments
    if (m_pBackground) m_pBackground->hide();
    if (m_pFallbackBackground) m_pFallbackBackground->hide();
    if (m_pTitle)      m_pTitle->hide();
    for (const MenuButton &btn : m_buttons) {
        btn.background->hide();
        if (btn.text)          btn.text->hide();
        if (btn.iconWhiteItem) btn.iconWhiteItem->hide();
        if (btn.iconBlackItem) btn.iconBlackItem->hide();
    }
}

/**
 * @brief Met à jour le bouton sélectionné
 * @param newIndex Index du bouton à sélectionner
 */
void StartMenu::updateSelection(int newIndex) {
    // Désélectionner l'ancien
    if (m_selectedIndex >= 0 && m_selectedIndex < m_buttons.size()) {
        m_buttons[m_selectedIndex].background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR));
        m_buttons[m_selectedIndex].text->setBrush(QBrush(BUTTON_TEXT_COLOR));
        if (m_buttons[m_selectedIndex].iconWhiteItem) m_buttons[m_selectedIndex].iconWhiteItem->show();
        if (m_buttons[m_selectedIndex].iconBlackItem) m_buttons[m_selectedIndex].iconBlackItem->hide();
    }

    // Met à jour l'index
    m_selectedIndex = newIndex;
    if (m_selectedIndex < 0)                   m_selectedIndex = m_buttons.size() - 1;
    if (m_selectedIndex >= m_buttons.size())   m_selectedIndex = 0;

    // Sélectionne le nouveau
    m_buttons[m_selectedIndex].background->setBrush(QBrush(BUTTON_BACKGROUND_COLOR_SELECTED));
    m_buttons[m_selectedIndex].text->setBrush(QBrush(BUTTON_TEXT_COLOR_SELECTED));
    if (m_buttons[m_selectedIndex].iconWhiteItem) m_buttons[m_selectedIndex].iconWhiteItem->hide();
    if (m_buttons[m_selectedIndex].iconBlackItem) m_buttons[m_selectedIndex].iconBlackItem->show();
}

/**
 * @brief Active le bouton actuellement sélectionné
 */
void StartMenu::activateSelected() {
    if (m_selectedIndex < 0 || m_selectedIndex >= m_buttons.size()) return;

    const QString &action = m_buttons[m_selectedIndex].action;
    if (action == "start") {
        emit startGame();
    } else if (action == "quit") {
        emit quitGame();
    }
}

/**
 * @brief Gère les clics de souris
 * @param mousePos Position du curseur
 */
void StartMenu::handleClick(QPointF mousePos) {
    if (!m_isVisible) return;

    for (int i = 0; i < m_buttons.size(); i++) {
        if (m_buttons[i].hitbox.contains(mousePos)) {
            updateSelection(i);
            activateSelected();
            return;
        }
    }
}

/**
 * @brief Gère la navigation clavier dans le menu
 * @param key Touche pressée
 */
void StartMenu::handleKeyPress(int key) {
    if (!m_isVisible) return;

    // Change le boutton séléctionné en fonction des touches pressé
    switch (key) {
        case Qt::Key_Up:
        case Qt::Key_W:
            updateSelection(m_selectedIndex - 1);
            break;

        case Qt::Key_Down:
        case Qt::Key_S:
            updateSelection(m_selectedIndex + 1);
            break;

        case Qt::Key_Return:
        case Qt::Key_Enter:
        case Qt::Key_Space:
            activateSelected();
            break;
    }
}
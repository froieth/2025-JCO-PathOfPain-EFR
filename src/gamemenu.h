/**
  \file
  \brief    Déclaration de la class gamemenu.
  \author   Ethan Froidevaux
  \date     mars 2026
*/

#ifndef PATHOFPAIN_GAMEMENU_H
#define PATHOFPAIN_GAMEMENU_H

#include <QFontDatabase>
#include <QGraphicsRectItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsPixmapItem>
#include <QObject>
#include "gamescene.h"
#include "resources.h"
#include "statistiques.h"
#include <QSoundEffect>

/**
 * @brief Classe qui permet de gérer le menu.
 */
class GameMenu : public QObject {
    Q_OBJECT

public:
    explicit GameMenu(GameScene* scene, int nbreLevel, statistiques* m_stats, QObject* parent = nullptr);
    ~GameMenu();

    void show();
    void hide();
    bool isVisible() const { return m_isVisible; }
    QString getNewLevel();


    void updateStats(statistiques* newStats);

    // Gérer les clics sur les boutons
    void handleClick(QPointF mousePos);
    void handleKeyPress(int key);

    signals:
        void resumeGame();
    void restartLevel();
    void quitGame();
    void changeLevel();

private:
    void createMenuElements();

    void updateButtonSelection(int direction);
    void activateSelectedButton();

    GameScene* m_pScene;
    bool m_isVisible;
    int m_selectedButtonIndex;
    int nbreLVL;
    bool buttonChangeLevel = false;
    statistiques* m_stats;
    QSoundEffect* m_musicAlert;
    bool isMusicAlertPlaying = false;

    // Éléments visuels
    QGraphicsRectItem* m_pBackground;
    QGraphicsPixmapItem* m_pMenuImage;
    QGraphicsSimpleTextItem* m_pTitle;

    struct MenuButton {
        QGraphicsRectItem* background;
        QGraphicsSimpleTextItem* text;
        QGraphicsPixmapItem* icon;
        QPixmap iconWhite;
        QPixmap iconBlack;
        QRectF hitbox;
        QString action;
        bool isLevelButton;
        bool isEnabled;
    };

    QList<MenuButton> m_buttons;

    // Constantes
    const int ACTION_BUTTON_SIZE = 100;  // Boutons carrés pour actions
    const int LEVEL_BUTTON_SIZE = 80;    // Boutons carrés pour niveaux
    const int BUTTON_SPACING = 15;
    const QColor BUTTON_BACKGROUND_COLOR = QColor(Qt::black);
    const QColor BUTTON_TEXT_COLOR = QColor(Qt::white);
    const QColor BUTTON_BACKGROUND_COLOR_DISABLED = QColor(Qt::gray);
    const QColor BUTTON_TEXT_COLOR_DISABLED = QColor(Qt::lightGray);

    // Police personnalisée
    int id = QFontDatabase::addApplicationFont(GameFramework::fontsPath() + "PixelArmy.ttf");
    QString PixelArmy = QFontDatabase::applicationFontFamilies(id).at(0);
};

#endif // PATHOFPAIN_GAMEMENU_H
/**
  \file
  \brief    Définition de la classe StartMenu.
  \author   Ethan Froidevaux
  \date     avril 2026
*/

// #ifndef PATHOFPAIN_STARTMENU_H
// #define PATHOFPAIN_STARTMENU_H

#pragma once
#include <QObject>
#include <QGraphicsRectItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsPixmapItem>
#include "gamescene.h"
#include "resources.h"

class StartMenu : public QObject {
    Q_OBJECT

public:
    explicit StartMenu(GameScene *scene, QObject *parent = nullptr);
    ~StartMenu();

    void show();
    void hide();
    void handleClick(QPointF mousePos);
    void handleKeyPress(int key);
    bool isVisible() const { return m_isVisible; }

signals:
    void startGame();
    void quitGame();

private:
    const QString PixelArmy   = "PixelArmy";
    const QColor BUTTON_BACKGROUND_COLOR          = QColor(30, 30, 30);
    const QColor BUTTON_BACKGROUND_COLOR_SELECTED = QColor(255, 255, 255);
    const QColor BUTTON_TEXT_COLOR                = QColor(255, 255, 255);
    const QColor BUTTON_TEXT_COLOR_SELECTED       = QColor(0, 0, 0);
    const int    BUTTON_WIDTH  = 300;
    const int    BUTTON_HEIGHT = 80;
    const int    BUTTON_SPACING = 20;

    struct MenuButton {
        QGraphicsRectItem *background = nullptr;
        QGraphicsSimpleTextItem *text = nullptr;
        QGraphicsPixmapItem *iconWhiteItem = nullptr;
        QGraphicsPixmapItem *iconBlackItem = nullptr;
        QPixmap iconWhite;
        QPixmap iconBlack;
        QRectF hitbox;
        QString action;
    };

    GameScene *m_pScene = nullptr;
    QGraphicsRectItem *m_pFallbackBackground = nullptr;
    QGraphicsPixmapItem *m_pBackground = nullptr;
    QGraphicsSimpleTextItem *m_pTitle = nullptr;
    QList<MenuButton> m_buttons;
    int m_selectedIndex = 0;
    bool m_isVisible = false;

    void createElements();
    void updateSelection(int newIndex);
    void activateSelected();
};
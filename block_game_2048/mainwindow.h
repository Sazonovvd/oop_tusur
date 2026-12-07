#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QRadioButton>
#include <QButtonGroup>
#include <QGridLayout>
#include "game.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void showMenu();
    void showSelectSize();
    void startGame();
    void showPause();
    void resumeGame();
    void restartGame();
    void quitApp();
    void onArrowKey(int key);

private:
    void buildMenuFrame();
    void buildSelectSizeFrame();
    void buildGameFrame();
    void buildPauseFrame();
    void updateBoard();
    QColor tileColor(int value) const;
    QColor textColor(int value) const;

    QStackedWidget *m_stack;

    // Frame 1: Menu
    QWidget *m_menuFrame;

    // Frame 4: Select size
    QWidget *m_selectFrame;
    QButtonGroup *m_sizeGroup;
    QRadioButton *m_radio3x3;
    QRadioButton *m_radio4x4;
    QRadioButton *m_radio5x5;
    QRadioButton *m_radio6x6;

    // Frame 3: Game
    QWidget *m_gameFrame;
    QLabel *m_scoreLabel;
    QVector<QVector<QLabel*>> m_tileLabels;
    QWidget *m_boardWidget;
    QGridLayout *m_boardLayout;

    // Frame 2: Pause
    QWidget *m_pauseFrame;

    Game *m_game;
    int m_selectedSize;
    bool m_gameActive;
};

#endif // MAINWINDOW_H
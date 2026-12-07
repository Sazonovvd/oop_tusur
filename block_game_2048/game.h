#ifndef GAME_H
#define GAME_H

#include <QVector>
#include <QRandomGenerator>

class Game
{
public:
    explicit Game(int size = 4);

    void reset();
    void moveLeft();
    void moveRight();
    void moveUp();
    void moveDown();
    bool isGameOver() const;
    bool hasWon() const;

    int size() const { return m_size; }
    int score() const { return m_score; }
    int bestTile() const;
    const QVector<QVector<int>>& board() const { return m_board; }

private:
    void addRandomTile();
    bool slideRow(QVector<int>& row);
    QVector<int> compress(const QVector<int>& row);
    QVector<int> merge(const QVector<int>& row);

    int m_size;
    int m_score;
    QVector<QVector<int>> m_board;
};

#endif // GAME_H
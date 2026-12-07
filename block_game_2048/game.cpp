#include "game.h"

Game::Game(int size)
    : m_size(size), m_score(0)
{
    reset();
}

void Game::reset()
{
    m_score = 0;
    m_board.clear();
    for (int i = 0; i < m_size; ++i) {
        m_board.append(QVector<int>(m_size, 0));
    }
    addRandomTile();
    addRandomTile();
}

void Game::addRandomTile()
{
    QVector<QPair<int,int>> empty;
    for (int r = 0; r < m_size; ++r)
        for (int c = 0; c < m_size; ++c)
            if (m_board[r][c] == 0)
                empty.append({r, c});

    if (empty.isEmpty()) return;

    int idx = QRandomGenerator::global()->bounded(empty.size());
    m_board[empty[idx].first][empty[idx].second] =
        (QRandomGenerator::global()->bounded(10) < 9) ? 2 : 4;
}

QVector<int> Game::compress(const QVector<int>& row)
{
    QVector<int> result;
    for (int v : row)
        if (v != 0) result.append(v);
    while (result.size() < row.size())
        result.append(0);
    return result;
}

QVector<int> Game::merge(const QVector<int>& row)
{
    QVector<int> result = row;
    for (int i = 0; i < result.size() - 1; ++i) {
        if (result[i] != 0 && result[i] == result[i+1]) {
            result[i] *= 2;
            m_score += result[i];
            result[i+1] = 0;
        }
    }
    return result;
}

bool Game::slideRow(QVector<int>& row)
{
    QVector<int> before = row;
    row = compress(row);
    row = merge(row);
    row = compress(row);
    return row != before;
}

void Game::moveLeft()
{
    bool changed = false;
    for (int r = 0; r < m_size; ++r)
        if (slideRow(m_board[r])) changed = true;
    if (changed) addRandomTile();
}

void Game::moveRight()
{
    bool changed = false;
    for (int r = 0; r < m_size; ++r) {
        QVector<int> row = m_board[r];
        std::reverse(row.begin(), row.end());
        slideRow(row);
        std::reverse(row.begin(), row.end());
        if (row != m_board[r]) changed = true;
        m_board[r] = row;
    }
    if (changed) addRandomTile();
}

void Game::moveUp()
{
    bool changed = false;
    for (int c = 0; c < m_size; ++c) {
        QVector<int> col;
        for (int r = 0; r < m_size; ++r) col.append(m_board[r][c]);
        QVector<int> before = col;
        slideRow(col);
        if (col != before) changed = true;
        for (int r = 0; r < m_size; ++r) m_board[r][c] = col[r];
    }
    if (changed) addRandomTile();
}

void Game::moveDown()
{
    bool changed = false;
    for (int c = 0; c < m_size; ++c) {
        QVector<int> col;
        for (int r = 0; r < m_size; ++r) col.append(m_board[r][c]);
        std::reverse(col.begin(), col.end());
        slideRow(col);
        std::reverse(col.begin(), col.end());
        QVector<int> newCol;
        for (int r = 0; r < m_size; ++r) newCol.append(m_board[r][c]);
        if (col != newCol) changed = true;
        for (int r = 0; r < m_size; ++r) m_board[r][c] = col[r];
    }
    if (changed) addRandomTile();
}

bool Game::isGameOver() const
{
    for (int r = 0; r < m_size; ++r)
        for (int c = 0; c < m_size; ++c) {
            if (m_board[r][c] == 0) return false;
            if (c < m_size-1 && m_board[r][c] == m_board[r][c+1]) return false;
            if (r < m_size-1 && m_board[r][c] == m_board[r+1][c]) return false;
        }
    return true;
}

bool Game::hasWon() const
{
    for (int r = 0; r < m_size; ++r)
        for (int c = 0; c < m_size; ++c)
            if (m_board[r][c] >= 2048) return true;
    return false;
}

int Game::bestTile() const
{
    int best = 0;
    for (int r = 0; r < m_size; ++r)
        for (int c = 0; c < m_size; ++c)
            if (m_board[r][c] > best) best = m_board[r][c];
    return best;
}
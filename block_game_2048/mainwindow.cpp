#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QMessageBox>
#include <QFont>

// ─── Цветовая палитра из скриншота ───
static const QColor BG_COLOR        = QColor(245, 213, 184);  // #F5D5B8
static const QColor HEADER_COLOR    = QColor(245, 213, 160);  // #F5D5A0
static const QColor BUTTON_COLOR    = QColor(232, 168, 124);  // #E8A87C
static const QColor BUTTON_HOVER    = QColor(220, 150, 100);
static const QColor GRID_BG         = QColor(232, 180, 140);  // рамка сетки
static const QColor CELL_EMPTY      = QColor(245, 220, 190);  // пустая клетка
static const QColor TEXT_DARK       = QColor(60, 40, 20);

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_stack(new QStackedWidget(this))
    , m_game(nullptr)
    , m_selectedSize(4)
    , m_gameActive(false)
{
    setCentralWidget(m_stack);
    setStyleSheet("QMainWindow { background-color: #F5D5B8; }");

    buildMenuFrame();
    buildSelectSizeFrame();
    buildGameFrame();
    buildPauseFrame();

    m_stack->addWidget(m_menuFrame);    // index 0
    m_stack->addWidget(m_pauseFrame);   // index 1
    m_stack->addWidget(m_gameFrame);    // index 2
    m_stack->addWidget(m_selectFrame);  // index 3

    showMenu();
}

// ═══════════════════════════════════════
//  FRAME 1 — Главное меню
// ═══════════════════════════════════════
void MainWindow::buildMenuFrame()
{
    m_menuFrame = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(m_menuFrame);
    layout->setContentsMargins(40, 60, 40, 40);

    QLabel *title = new QLabel("2048");
    QFont titleFont("Segoe UI", 48, QFont::Bold);
    title->setFont(titleFont);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("color: #3C2814;");
    layout->addWidget(title);
    layout->addSpacing(60);

    auto makeButton = [this](const QString &text, auto slot) {
        QPushButton *btn = new QPushButton(text);
        QFont f("Segoe UI", 18);
        btn->setFont(f);
        btn->setFixedHeight(55);
        btn->setStyleSheet(
            "QPushButton { background-color: #E8A87C; color: #3C2814; "
            "border: none; border-radius: 4px; padding: 10px; }"
            "QPushButton:hover { background-color: #DC9664; }"
            "QPushButton:pressed { background-color: #C88050; }"
        );
        connect(btn, &QPushButton::clicked, this, slot);
        return btn;
    };

    layout->addWidget(makeButton("play", &MainWindow::showSelectSize));
    layout->addSpacing(15);
    layout->addWidget(makeButton("quit", &MainWindow::quitApp));
    layout->addStretch();
}

// ═══════════════════════════════════════
//  FRAME 4 — Выбор размера поля
// ═══════════════════════════════════════
void MainWindow::buildSelectSizeFrame()
{
    m_selectFrame = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(m_selectFrame);
    mainLayout->setContentsMargins(30, 20, 30, 20);

    // Заголовок
    QLabel *title = new QLabel("2048");
    QFont titleFont("Segoe UI", 36, QFont::Bold);
    title->setFont(titleFont);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("color: #3C2814;");
    mainLayout->addWidget(title);
    mainLayout->addSpacing(20);

    // Панель выбора
    QWidget *panel = new QWidget;
    panel->setStyleSheet("background-color: #E8C8A0; border-radius: 8px;");
    QVBoxLayout *panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(20, 15, 20, 15);

    QLabel *selectLabel = new QLabel("Select field size");
    QFont f1("Segoe UI", 14);
    selectLabel->setFont(f1);
    selectLabel->setStyleSheet("color: #3C2814;");
    panelLayout->addWidget(selectLabel);

    m_sizeGroup = new QButtonGroup(this);
    m_sizeGroup->setExclusive(true);

    auto makeRadio = [this, panelLayout](const QString &text, int id) {
        QRadioButton *rb = new QRadioButton(text);
        QFont f("Segoe UI", 13);
        rb->setFont(f);
        rb->setStyleSheet(
            "QRadioButton { color: #3C2814; spacing: 8px; }"
            "QRadioButton::indicator { width: 14px; height: 14px; "
            "border-radius: 7px; border: 2px solid #C8A070; "
            "background: #F5D5B8; }"
            "QRadioButton::indicator:checked { background: #E8A87C; }"
        );
        m_sizeGroup->addButton(rb, id);
        panelLayout->addWidget(rb);
        return rb;
    };

    m_radio3x3 = makeRadio("3×3 hard", 3);
    m_radio4x4 = makeRadio("4×4 classic", 4);
    m_radio5x5 = makeRadio("5×5 normal", 5);
    m_radio6x6 = makeRadio("6×6 easy", 6);

    m_radio4x4->setChecked(true);
    mainLayout->addWidget(panel);
    mainLayout->addStretch();

    // Нижние кнопки
    QHBoxLayout *bottomLayout = new QHBoxLayout;

    QPushButton *backBtn = new QPushButton("←");
    QFont backFont("Segoe UI", 20);
    backBtn->setFont(backFont);
    backBtn->setFixedSize(60, 45);
    backBtn->setStyleSheet(
        "QPushButton { background-color: #E8A87C; color: #3C2814; "
        "border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #DC9664; }"
    );
    connect(backBtn, &QPushButton::clicked, this, &MainWindow::showMenu);
    bottomLayout->addWidget(backBtn);

    bottomLayout->addStretch();

    QPushButton *playBtn = new QPushButton("play");
    QFont playFont("Segoe UI", 18);
    playBtn->setFont(playFont);
    playBtn->setFixedHeight(45);
    playBtn->setMinimumWidth(120);
    playBtn->setStyleSheet(
        "QPushButton { background-color: #E8A87C; color: #3C2814; "
        "border: none; border-radius: 4px; padding: 10px 30px; }"
        "QPushButton:hover { background-color: #DC9664; }"
    );
    connect(playBtn, &QPushButton::clicked, this, &MainWindow::startGame);
    bottomLayout->addWidget(playBtn);

    mainLayout->addLayout(bottomLayout);
}

// ═══════════════════════════════════════
//  FRAME 3 — Игровое поле
// ═══════════════════════════════════════
void MainWindow::buildGameFrame()
{
    m_gameFrame = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(m_gameFrame);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Хедер
    QWidget *header = new QWidget;
    header->setFixedHeight(50);
    header->setStyleSheet("background-color: #F5D5A0;");
    QHBoxLayout *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(15, 0, 15, 0);

    QLabel *headerTitle = new QLabel("2048");
    QFont hf("Segoe UI", 16, QFont::Bold);
    headerTitle->setFont(hf);
    headerTitle->setStyleSheet("color: #3C2814;");
    headerLayout->addWidget(headerTitle);

    headerLayout->addStretch();

    m_scoreLabel = new QLabel("Score: 0");
    QFont sf("Segoe UI", 14);
    m_scoreLabel->setFont(sf);
    m_scoreLabel->setStyleSheet("color: #3C2814;");
    headerLayout->addWidget(m_scoreLabel);

    headerLayout->addSpacing(15);

    QPushButton *pauseBtn = new QPushButton("‖");
    QFont pf("Segoe UI", 18);
    pauseBtn->setFont(pf);
    pauseBtn->setFixedSize(40, 36);
    pauseBtn->setStyleSheet(
        "QPushButton { background-color: #E8A87C; color: #3C2814; "
        "border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #DC9664; }"
    );
    connect(pauseBtn, &QPushButton::clicked, this, &MainWindow::showPause);
    headerLayout->addWidget(pauseBtn);

    mainLayout->addWidget(header);

    // Игровое поле
    m_boardWidget = new QWidget;
    m_boardWidget->setStyleSheet("background-color: #E8B48C; border-radius: 8px;");
    m_boardLayout = new QGridLayout(m_boardWidget);
    m_boardLayout->setContentsMargins(8, 8, 8, 8);
    m_boardLayout->setSpacing(6);

    mainLayout->addWidget(m_boardWidget, 1);
    mainLayout->addSpacing(20);
}

void MainWindow::updateBoard()
{
    if (!m_game) return;

    int size = m_game->size();
    m_scoreLabel->setText(QString("Score: %1").arg(m_game->score()));

    // Очищаем старую сетку
    QLayoutItem *item;
    while ((item = m_boardLayout->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
    m_tileLabels.clear();

    int cellSize = qMin(320, 400) / size;

    for (int r = 0; r < size; ++r) {
        QVector<QLabel*> row;
        for (int c = 0; c < size; ++c) {
            QLabel *label = new QLabel;
            label->setFixedSize(cellSize, cellSize);
            label->setAlignment(Qt::AlignCenter);

            int val = m_game->board()[r][c];
            label->setText(val > 0 ? QString::number(val) : "");

            QFont f("Segoe UI", val >= 1024 ? 14 : (val >= 128 ? 18 : 22), QFont::Bold);
            label->setFont(f);

            label->setStyleSheet(
                QString("background-color: %1; color: %2; "
                        "border-radius: 4px;")
                .arg(tileColor(val).name())
                .arg(textColor(val).name())
            );

            m_boardLayout->addWidget(label, r, c);
            row.append(label);
        }
        m_tileLabels.append(row);
    }

    // Обновляем размер boardWidget
    int totalSize = size * cellSize + (size + 1) * 6 + 16;
    m_boardWidget->setFixedSize(totalSize, totalSize);

    // Проверяем конец игры
    if (m_game->isGameOver()) {
        m_gameActive = false;
        QMessageBox::information(this, "Game Over",
            QString("Game Over!\nFinal score: %1").arg(m_game->score()));
    }
    if (m_game->hasWon() && m_gameActive) {
        m_gameActive = false;
        QMessageBox::information(this, "You Win!",
            QString("Congratulations! You reached 2048!\nScore: %1").arg(m_game->score()));
    }
}

QColor MainWindow::tileColor(int value) const
{
    switch (value) {
        case 0:    return CELL_EMPTY;
        case 2:    return QColor(245, 230, 210);
        case 4:    return QColor(245, 220, 195);
        case 8:    return QColor(245, 200, 160);
        case 16:   return QColor(245, 180, 130);
        case 32:   return QColor(245, 160, 110);
        case 64:   return QColor(245, 140, 90);
        case 128:  return QColor(245, 213, 130);
        case 256:  return QColor(245, 200, 100);
        case 512:  return QColor(245, 185, 70);
        case 1024: return QColor(245, 170, 50);
        case 2048: return QColor(245, 155, 30);
        default:   return QColor(200, 130, 60);
    }
}

QColor MainWindow::textColor(int value) const
{
    return (value <= 4) ? QColor(120, 100, 80) : TEXT_DARK;
}

// ═══════════════════════════════════════
//  FRAME 2 — Пауза
// ═══════════════════════════════════════
void MainWindow::buildPauseFrame()
{
    m_pauseFrame = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(m_pauseFrame);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Хедер
    QWidget *header = new QWidget;
    header->setFixedHeight(50);
    header->setStyleSheet("background-color: #F5D5A0;");
    QHBoxLayout *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(15, 0, 15, 0);

    QLabel *headerTitle = new QLabel("2048");
    QFont hf("Segoe UI", 16, QFont::Bold);
    headerTitle->setFont(hf);
    headerTitle->setStyleSheet("color: #3C2814;");
    headerLayout->addWidget(headerTitle);

    QLabel *pauseTitle = new QLabel("PAUSE");
    QFont pf("Segoe UI", 22, QFont::Bold);
    pauseTitle->setFont(pf);
    pauseTitle->setStyleSheet("color: #3C2814;");
    headerLayout->addWidget(pauseTitle);
    headerLayout->addStretch();

    mainLayout->addWidget(header);
    mainLayout->addSpacing(40);

    auto makePauseButton = [this](const QString &text, auto slot) {
        QPushButton *btn = new QPushButton(text);
        QFont f("Segoe UI", 18);
        btn->setFont(f);
        btn->setFixedHeight(50);
        btn->setMinimumWidth(200);
        btn->setStyleSheet(
            "QPushButton { background-color: #E8A87C; color: #3C2814; "
            "border: none; border-radius: 4px; padding: 10px; }"
            "QPushButton:hover { background-color: #DC9664; }"
        );
        connect(btn, &QPushButton::clicked, this, slot);
        return btn;
    };

    mainLayout->addWidget(makePauseButton("resume", &MainWindow::resumeGame), 0, Qt::AlignCenter);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(makePauseButton("restart", &MainWindow::restartGame), 0, Qt::AlignCenter);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(makePauseButton("quit", &MainWindow::quitApp), 0, Qt::AlignCenter);
    mainLayout->addStretch();
}

// ═══════════════════════════════════════
//  Навигация между экранами
// ═══════════════════════════════════════
void MainWindow::showMenu()
{
    m_stack->setCurrentIndex(0);
}

void MainWindow::showSelectSize()
{
    m_stack->setCurrentIndex(3);
}

void MainWindow::startGame()
{
    m_selectedSize = m_sizeGroup->checkedId();
    if (m_selectedSize < 0) m_selectedSize = 4;

    delete m_game;
    m_game = new Game(m_selectedSize);
    m_gameActive = true;

    updateBoard();
    m_stack->setCurrentIndex(2);
    setFocus();
}

void MainWindow::showPause()
{
    if (m_gameActive) {
        m_gameActive = false;
        m_stack->setCurrentIndex(1);
    }
}

void MainWindow::resumeGame()
{
    m_gameActive = true;
    m_stack->setCurrentIndex(2);
    setFocus();
}

void MainWindow::restartGame()
{
    if (m_game) {
        m_game->reset();
        m_gameActive = true;
        updateBoard();
    }
    m_stack->setCurrentIndex(2);
    setFocus();
}

void MainWindow::quitApp()
{
    QApplication::quit();
}

// ═══════════════════════════════════════
//  Обработка клавиш
// ═══════════════════════════════════════
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (!m_gameActive || !m_game) {
        QMainWindow::keyPressEvent(event);
        return;
    }

    switch (event->key()) {
        case Qt::Key_Left:
        case Qt::Key_A:
            m_game->moveLeft();
            updateBoard();
            break;
        case Qt::Key_Right:
        case Qt::Key_D:
            m_game->moveRight();
            updateBoard();
            break;
        case Qt::Key_Up:
        case Qt::Key_W:
            m_game->moveUp();
            updateBoard();
            break;
        case Qt::Key_Down:
        case Qt::Key_S:
            m_game->moveDown();
            updateBoard();
            break;
        case Qt::Key_Escape:
        case Qt::Key_P:
            showPause();
            break;
        default:
            QMainWindow::keyPressEvent(event);
    }
}
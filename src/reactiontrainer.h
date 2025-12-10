#ifndef REACTIONTRAINER_H
#define REACTIONTRAINER_H

#include <QWidget>
#include <QTimer>
#include <QElapsedTimer>

class QComboBox;
class QPushButton;
class QLabel;

class ReactionTrainer : public QWidget
{
    Q_OBJECT

public:
    ReactionTrainer(QWidget *parent = nullptr);
    ~ReactionTrainer();

    // Добавлено для тестирования
    QComboBox* getModeComboBox() const { return modeComboBox; }
    QPushButton* getStartButton() const { return startButton; }
    QPushButton* getReactionButton() const { return reactionButton; }
    QLabel* getStatusLabel() const { return statusLabel; }
    QLabel* getBestScoreLabel() const { return bestScoreLabel; }
    QLabel* getInstructionLabel() const { return instructionLabel; }

private slots:
    void changeGameMode(int index);
    void startGame();
    void onReactionButtonClicked();
    void updateTimer();

private:
    void setupUI();
    void startTrafficLightMode();
    void startColorChangeMode();
    void startShapeAppearMode();
    void startNumberMemoryMode();
    void showResult();
    void paintEvent(QPaintEvent *event) override;

    // Новые методы для обработки циклов
    void processTrafficLightCycle(int cyclesLeft);
    void processFalseShapes(int shapesLeft);

    // UI элементы
    QComboBox *modeComboBox;
    QPushButton *startButton;
    QPushButton *reactionButton;
    QLabel *statusLabel;
    QLabel *bestScoreLabel;
    QLabel *instructionLabel;
    QWidget *displayWidget;

    // Таймеры
    QTimer *gameTimer;
    QElapsedTimer reactionTimer;

    // Переменные игры
    int currentMode;
    bool isWaiting;
    bool canReact;
    int currentReactionTime;
    int bestScore;
    int gamePhase;

    // Для режимов
    QString currentShape;
    QString displayedNumber;
    QString targetNumber;
    int currentTargetNumberIndex;
    int targetNumberPosition;
};

#endif // REACTIONTRAINER_H

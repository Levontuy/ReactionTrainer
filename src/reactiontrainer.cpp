#include "ReactionTrainer.h"

#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QTime>
#include <QPainter>
#include <QRandomGenerator>
#include <QPaintEvent>
#include <QMessageBox>

ReactionTrainer::ReactionTrainer(QWidget *parent)
    : QWidget(parent)
    , currentMode(0)
    , isWaiting(false)
    , canReact(false)
    , currentReactionTime(0)
    , bestScore(9999)
    , gamePhase(0)
    , currentTargetNumberIndex(0)
    , targetNumberPosition(0)
{
    setupUI();

    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &ReactionTrainer::updateTimer);
}

ReactionTrainer::~ReactionTrainer()
{
}

void ReactionTrainer::setupUI()
{
    setWindowTitle("Тренажер Реакции");
    setFixedSize(500, 500);

    // Создание элементов интерфейса
    modeComboBox = new QComboBox(this);
    modeComboBox->setObjectName("modeComboBox");
    modeComboBox->addItem("Светофор");
    modeComboBox->addItem("Смена цвета");
    modeComboBox->addItem("Появление фигуры");
    modeComboBox->addItem("Запоминание чисел");

    startButton = new QPushButton("Начать игру", this);
    startButton->setObjectName("startButton");

    reactionButton = new QPushButton("Нажми когда готов!", this);
    reactionButton->setObjectName("reactionButton");
    reactionButton->setEnabled(false);

    // Увеличиваем размер кнопки
    reactionButton->setMinimumHeight(60);
    QFont reactionFont = reactionButton->font();
    reactionFont.setPointSize(12);
    reactionButton->setFont(reactionFont);

    // Виджет для отображения
    displayWidget = new QWidget(this);
    displayWidget->setMinimumSize(150, 150);
    displayWidget->setStyleSheet("background-color: white; border: 2px solid black;");
    displayWidget->setVisible(false);

    statusLabel = new QLabel("Выберите режим и нажмите 'Начать игру'", this);
    statusLabel->setObjectName("statusLabel");
    statusLabel->setAlignment(Qt::AlignCenter);

    bestScoreLabel = new QLabel("Лучший результат: --", this);
    bestScoreLabel->setObjectName("bestScoreLabel");
    bestScoreLabel->setAlignment(Qt::AlignCenter);

    instructionLabel = new QLabel("", this);
    instructionLabel->setObjectName("instructionLabel");
    instructionLabel->setAlignment(Qt::AlignCenter);

    // Настройка компоновки
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QHBoxLayout *topLayout = new QHBoxLayout();
    topLayout->addWidget(new QLabel("Режим:", this));
    topLayout->addWidget(modeComboBox);
    topLayout->addWidget(startButton);

    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(statusLabel);
    mainLayout->addWidget(displayWidget);
    mainLayout->addWidget(reactionButton);
    mainLayout->addWidget(instructionLabel);
    mainLayout->addWidget(bestScoreLabel);

    // Растягивающее пространство
    mainLayout->insertStretch(2, 1);

    // Подключение сигналов
    connect(startButton, &QPushButton::clicked, this, &ReactionTrainer::startGame);
    connect(reactionButton, &QPushButton::clicked, this, &ReactionTrainer::onReactionButtonClicked);
    connect(modeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ReactionTrainer::changeGameMode);
}

void ReactionTrainer::changeGameMode(int index)
{
    currentMode = index;
    statusLabel->setText("Выберите режим и нажмите 'Начать игру'");
    bestScoreLabel->setText("Лучший результат: --");
    reactionButton->setEnabled(false);
    displayWidget->setVisible(false);

    // Останавливаем таймеры при смене режима
    gameTimer->stop();
}

void ReactionTrainer::startGame()
{
    isWaiting = true;
    canReact = false;
    gamePhase = 0;
    reactionButton->setEnabled(true);
    startButton->setEnabled(false);
    displayWidget->setVisible(true);

    // Останавливаем предыдущие таймеры
    gameTimer->stop();

    // Сбрасываем отображение
    currentShape = "";
    displayedNumber = "";
    displayWidget->setStyleSheet("background-color: white; border: 2px solid black;");

    switch(currentMode) {
    case 0: // TRAFFIC_LIGHT
        startTrafficLightMode();
        break;
    case 1: // COLOR_CHANGE
        startColorChangeMode();
        break;
    case 2: // SHAPE_APPEAR
        startShapeAppearMode();
        break;
    case 3: // NUMBER_MEMORY
        startNumberMemoryMode();
        break;
    }
}

void ReactionTrainer::startTrafficLightMode()
{
    statusLabel->setText("Следите за светофором...");
    instructionLabel->setText("Ждите зеленый свет! Красный и желтый - не нажимать!");
    reactionButton->setText("Нажми когда загорится ЗЕЛЕНЫЙ!");

    // Начинаем с красного
    displayWidget->setStyleSheet("background-color: red; border: 2px solid black;");

    // СЛУЧАЙНОЕ количество дополнительных циклов красный-желтый (0-2 раза)
    int extraCycles = QRandomGenerator::global()->bounded(0, 3);

    // Используем метод для обработки циклов вместо лямбды с auto
    processTrafficLightCycle(extraCycles);
}

// Новый метод для обработки циклов светофора
void ReactionTrainer::processTrafficLightCycle(int cyclesLeft)
{
    if (!isWaiting) return;

    if (cyclesLeft > 0) {
        // Переход к желтому через случайное время
        int yellowDelay = QRandomGenerator::global()->bounded(800, 2000);
        QTimer::singleShot(yellowDelay, this, [this, cyclesLeft]() {
            if (isWaiting) {
                displayWidget->setStyleSheet("background-color: yellow; border: 2px solid black;");
                statusLabel->setText("ЖЕЛТЫЙ! Но это не зеленый...");

                // Возврат к красному
                int redDelay = QRandomGenerator::global()->bounded(800, 2000);
                QTimer::singleShot(redDelay, this, [this, cyclesLeft]() {
                    if (isWaiting) {
                        displayWidget->setStyleSheet("background-color: red; border: 2px solid black;");
                        statusLabel->setText("Снова КРАСНЫЙ! Ждите...");
                        processTrafficLightCycle(cyclesLeft - 1);
                    }
                });
            }
        });
    } else {
        // Финальный переход к зеленому
        int finalYellowDelay = QRandomGenerator::global()->bounded(500, 1500);
        QTimer::singleShot(finalYellowDelay, this, [this]() {
            if (isWaiting) {
                displayWidget->setStyleSheet("background-color: yellow; border: 2px solid black;");
                statusLabel->setText("ЖЕЛТЫЙ! Готовьтесь...");

                // Финальный зеленый
                int greenDelay = QRandomGenerator::global()->bounded(500, 1500);
                QTimer::singleShot(greenDelay, this, [this]() {
                    if (isWaiting) {
                        canReact = true;
                        reactionTimer.start();
                        displayWidget->setStyleSheet("background-color: green; border: 2px solid black;");
                        statusLabel->setText("ЗЕЛЕНЫЙ! Нажимайте!");
                    }
                });
            }
        });
    }
}

void ReactionTrainer::startColorChangeMode()
{
    statusLabel->setText("Следите за цветом...");
    instructionLabel->setText("Ждите синий цвет! Другие цвета - не нажимать!");
    reactionButton->setText("Нажми когда появится СИНИЙ цвет!");

    gamePhase = 0;

    // СЛУЧАЙНОЕ количество ложных цветов перед синим (3-8 раз)
    int falseColorsCount = QRandomGenerator::global()->bounded(3, 9);
    targetNumberPosition = falseColorsCount;

    // СЛУЧАЙНЫЙ интервал между сменами цвета (400-1200 мс)
    int randomInterval = QRandomGenerator::global()->bounded(400, 1200);
    gameTimer->start(randomInterval);
}

void ReactionTrainer::startShapeAppearMode()
{
    statusLabel->setText("Следите за экраном...");
    instructionLabel->setText("Ждите появление круга! Другие фигуры - не нажимать!");
    reactionButton->setText("Нажми когда появится КРУГ!");

    // Делаем поле прозрачным для фигур
    displayWidget->setStyleSheet("background-color: transparent; border: 2px solid black;");

    // СЛУЧАЙНОЕ количество ложных фигур перед кругом (0-4 фигур)
    int falseShapesCount = QRandomGenerator::global()->bounded(0, 5);

    // Используем метод для показа ложных фигур
    processFalseShapes(falseShapesCount);
}

// Новый метод для обработки ложных фигур
void ReactionTrainer::processFalseShapes(int shapesLeft)
{
    if (!isWaiting) return;

    if (shapesLeft > 0) {
        // СЛУЧАЙНАЯ задержка перед следующей фигурой (300-1500 мс)
        int delay = QRandomGenerator::global()->bounded(300, 1500);
        QTimer::singleShot(delay, this, [this, shapesLeft]() {
            if (isWaiting) {
                // СЛУЧАЙНАЯ ложная фигура
                QString falseShape = QRandomGenerator::global()->bounded(0, 2) == 0 ? "square" : "triangle";
                currentShape = falseShape;
                statusLabel->setText("Ложная фигура! Не нажимать!");
                update();

                // СЛУЧАЙНОЕ время показа ложной фигуры (400-1000 мс)
                int showTime = QRandomGenerator::global()->bounded(400, 1000);
                QTimer::singleShot(showTime, this, [this, shapesLeft]() {
                    if (isWaiting) {
                        currentShape = "";
                        update();
                        processFalseShapes(shapesLeft - 1);
                    }
                });
            }
        });
    } else {
        // Показываем круг после всех ложных фигур
        int finalDelay = QRandomGenerator::global()->bounded(500, 2000);
        QTimer::singleShot(finalDelay, this, [this]() {
            if (isWaiting) {
                canReact = true;
                reactionTimer.start();
                currentShape = "circle";
                statusLabel->setText("КРУГ! Нажимайте!");
                update();
            }
        });
    }
}

void ReactionTrainer::startNumberMemoryMode()
{
    statusLabel->setText("Запомните число...");
    instructionLabel->setText("Запомните показанное число!");
    reactionButton->setText("Нажми когда увидите это число снова!");

    // Делаем поле прозрачным для чисел
    displayWidget->setStyleSheet("background-color: transparent; border: 2px solid black;");

    // Генерируем случайное число
    targetNumber = QString::number(QRandomGenerator::global()->bounded(10, 100));
    displayedNumber = targetNumber;
    update();

    // Показываем число случайное время (1500-2500 мс)
    int showTime = QRandomGenerator::global()->bounded(1500, 2500);
    QTimer::singleShot(showTime, this, [this]() {
        displayedNumber = "";
        update();

        // СЛУЧАЙНАЯ задержка перед началом последовательности
        int sequenceDelay = QRandomGenerator::global()->bounded(2000, 4000);
        QTimer::singleShot(sequenceDelay, this, [this]() {
            if (isWaiting) {
                // СЛУЧАЙНОЕ количество чисел в последовательности (4-10 чисел)
                int sequenceLength = QRandomGenerator::global()->bounded(4, 11);
                // СЛУЧАЙНАЯ позиция целевого числа в последовательности (не первая и не последняя)
                targetNumberPosition = QRandomGenerator::global()->bounded(2, sequenceLength - 1);

                gamePhase = 0;
                // СЛУЧАЙНЫЙ интервал между числами (800-1500 мс)
                int randomInterval = QRandomGenerator::global()->bounded(800, 1500);
                gameTimer->start(randomInterval);
            }
        });
    });
}

void ReactionTrainer::onReactionButtonClicked()
{
    if (!isWaiting) return;

    if (!canReact) {
        // Слишком рано
        statusLabel->setText("Слишком рано! Начинаем заново...");
        reactionButton->setEnabled(false);
        displayWidget->setVisible(false);
        QTimer::singleShot(2000, this, [this]() {
            startGame();
        });
        return;
    }

    currentReactionTime = reactionTimer.elapsed();
    isWaiting = false;
    canReact = false;
    showResult();
}

void ReactionTrainer::updateTimer()
{
    if (currentMode == 1) { // COLOR_CHANGE
        gamePhase++;

        if (gamePhase < targetNumberPosition) {
            // Показываем случайные ложные цвета
            QString color;
            switch (QRandomGenerator::global()->bounded(0, 3)) {
            case 0:
                color = "yellow";
                statusLabel->setText("Желтый - не нажимать!");
                break;
            case 1:
                color = "red";
                statusLabel->setText("Красный - не нажимать!");
                break;
            case 2:
                color = "green";
                statusLabel->setText("Зеленый - не нажимать!");
                break;
            }
            displayWidget->setStyleSheet(QString("background-color: %1; border: 2px solid black;").arg(color));

            // СЛУЧАЙНЫЙ интервал до следующего цвета
            int nextInterval = QRandomGenerator::global()->bounded(400, 1200);
            gameTimer->start(nextInterval);
        }
        else if (gamePhase == targetNumberPosition) {
            // Показываем синий цвет - можно реагировать
            displayWidget->setStyleSheet("background-color: blue; border: 2px solid black;");
            canReact = true;
            reactionTimer.start();
            statusLabel->setText("СИНИЙ! Нажимайте!");
            gameTimer->stop();
        }
    }
    else if (currentMode == 3) { // NUMBER_MEMORY
        gamePhase++;

        if (gamePhase < targetNumberPosition) {
            // Показываем случайные числа (не равные целевому)
            QString randomNum;
            do {
                randomNum = QString::number(QRandomGenerator::global()->bounded(10, 100));
            } while (randomNum == targetNumber);
            displayedNumber = randomNum;
            statusLabel->setText("Следите за числами...");

            // СЛУЧАЙНЫЙ интервал до следующего числа
            int nextInterval = QRandomGenerator::global()->bounded(800, 1500);
            gameTimer->start(nextInterval);
        }
        else if (gamePhase == targetNumberPosition) {
            // Показываем целевое число - можно реагировать
            displayedNumber = targetNumber;
            canReact = true;
            reactionTimer.start();
            statusLabel->setText("Запомненное число! Нажимайте!");
            gameTimer->stop();
        }
        update();
    }
}

void ReactionTrainer::showResult()
{
    QString resultText = QString("Ваша реакция: %1 мс").arg(currentReactionTime);

    if (currentReactionTime < bestScore) {
        bestScore = currentReactionTime;
        resultText += " - НОВЫЙ РЕКОРД!";
    }

    statusLabel->setText(resultText);
    bestScoreLabel->setText(QString("Лучший результат: %1 мс").arg(bestScore));

    reactionButton->setEnabled(false);
    startButton->setEnabled(true);
    reactionButton->setText("Нажми когда готов!");
    displayWidget->setVisible(false);

    // Очистка
    currentShape = "";
    displayedNumber = "";
}

void ReactionTrainer::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    QRect displayRect = displayWidget->geometry();

    // Рисуем фигуры для режима появления фигур
    if (currentMode == 2 && !currentShape.isEmpty()) { // SHAPE_APPEAR
        if (currentShape == "circle") {
            painter.setBrush(QBrush(Qt::red));
            painter.setPen(QPen(Qt::black, 2));
            painter.drawEllipse(displayRect.center(), 50, 50);
        }
        else if (currentShape == "square") {
            painter.setBrush(QBrush(Qt::blue));
            painter.setPen(QPen(Qt::black, 2));
            painter.drawRect(displayRect.center().x() - 40, displayRect.center().y() - 40, 80, 80);
        }
        else if (currentShape == "triangle") {
            painter.setBrush(QBrush(Qt::green));
            painter.setPen(QPen(Qt::black, 2));
            QPolygon triangle;
            triangle << QPoint(displayRect.center().x(), displayRect.center().y() - 40)
                     << QPoint(displayRect.center().x() - 40, displayRect.center().y() + 40)
                     << QPoint(displayRect.center().x() + 40, displayRect.center().y() + 40);
            painter.drawPolygon(triangle);
        }
    }

    // Рисуем числа для режима запоминания чисел
    if (currentMode == 3 && !displayedNumber.isEmpty()) { // NUMBER_MEMORY
        QFont font = painter.font();
        font.setPointSize(36);
        font.setBold(true);
        painter.setFont(font);
        painter.setPen(Qt::darkBlue);
        painter.drawText(displayRect, Qt::AlignCenter, displayedNumber);
    }
}


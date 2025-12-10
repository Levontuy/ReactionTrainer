#include "../src/reactiontrainer.h"
#include <QtTest/QTest>
#include <QSignalSpy>
#include <QTimer>
#include <QComboBox>      // ДОБАВЬТЕ ЭТО
#include <QPushButton>    // ДОБАВЬТЕ ЭТО
#include <QLabel>         // ДОБАВЬТЕ ЭТО
#include <QApplication>   // ДОБАВЬТЕ ЭТО (для тестов)

class ReactionTrainerTest : public QObject
{
    Q_OBJECT

private slots:
    void testInitialState();
    void testModeChange();
    void testTrafficLightMode();
    void testColorChangeMode();
    void testShapeAppearMode();
    void testNumberMemoryMode();
    void testEarlyClick();
    void testScoreTracking();

private:
    void simulateDelay(int ms);
};

void ReactionTrainerTest::simulateDelay(int ms)
{
    QTimer timer;
    timer.setSingleShot(true);
    QEventLoop loop;
    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    timer.start(ms);
    loop.exec();
}

void ReactionTrainerTest::testInitialState()
{
    ReactionTrainer trainer;

    QVERIFY(trainer.findChild<QComboBox*>("modeComboBox") != nullptr);
    QVERIFY(trainer.findChild<QPushButton*>("startButton") != nullptr);
    QVERIFY(trainer.findChild<QPushButton*>("reactionButton") != nullptr);
    QVERIFY(trainer.findChild<QLabel*>("statusLabel") != nullptr);

    QLabel* statusLabel = trainer.findChild<QLabel*>("statusLabel");
    QVERIFY(statusLabel->text().contains("Выберите режим"));

    QPushButton* reactionButton = trainer.findChild<QPushButton*>("reactionButton");
    QVERIFY(!reactionButton->isEnabled());
}

void ReactionTrainerTest::testModeChange()
{
    ReactionTrainer trainer;

    QComboBox* modeComboBox = trainer.findChild<QComboBox*>("modeComboBox");
    QVERIFY(modeComboBox != nullptr);

    // Тест смены режимов
    modeComboBox->setCurrentIndex(0);
    QCOMPARE(modeComboBox->currentText(), QString("Светофор"));

    modeComboBox->setCurrentIndex(1);
    QCOMPARE(modeComboBox->currentText(), QString("Смена цвета"));

    modeComboBox->setCurrentIndex(2);
    QCOMPARE(modeComboBox->currentText(), QString("Появление фигуры"));

    modeComboBox->setCurrentIndex(3);
    QCOMPARE(modeComboBox->currentText(), QString("Запоминание чисел"));
}

void ReactionTrainerTest::testTrafficLightMode()
{
    ReactionTrainer trainer;

    QComboBox* modeComboBox = trainer.findChild<QComboBox*>("modeComboBox");
    QPushButton* startButton = trainer.findChild<QPushButton*>("startButton");
    QPushButton* reactionButton = trainer.findChild<QPushButton*>("reactionButton");
    QLabel* statusLabel = trainer.findChild<QLabel*>("statusLabel");

    // Выбираем режим светофора
    modeComboBox->setCurrentIndex(0);

    // Начинаем игру
    startButton->click();

    // Проверяем начальное состояние
    QVERIFY(!startButton->isEnabled());
    QVERIFY(reactionButton->isEnabled());
    QVERIFY(statusLabel->text().contains("Следите за светофором"));

    // Ждем немного для инициализации
    simulateDelay(100);
}

void ReactionTrainerTest::testColorChangeMode()
{
    ReactionTrainer trainer;

    QComboBox* modeComboBox = trainer.findChild<QComboBox*>("modeComboBox");
    QPushButton* startButton = trainer.findChild<QPushButton*>("startButton");
    QPushButton* reactionButton = trainer.findChild<QPushButton*>("reactionButton");
    QLabel* statusLabel = trainer.findChild<QLabel*>("statusLabel");
    QLabel* instructionLabel = trainer.findChild<QLabel*>("instructionLabel");

    // Выбираем режим смены цвета
    modeComboBox->setCurrentIndex(1);

    // Проверяем инструкции
    startButton->click();

    QVERIFY(instructionLabel->text().contains("синий цвет"));
    QVERIFY(statusLabel->text().contains("Следите за цветом"));

    // Ждем немного
    simulateDelay(100);
}

void ReactionTrainerTest::testShapeAppearMode()
{
    ReactionTrainer trainer;

    QComboBox* modeComboBox = trainer.findChild<QComboBox*>("modeComboBox");
    QPushButton* startButton = trainer.findChild<QPushButton*>("startButton");
    QPushButton* reactionButton = trainer.findChild<QPushButton*>("reactionButton");
    QLabel* statusLabel = trainer.findChild<QLabel*>("statusLabel");
    QLabel* instructionLabel = trainer.findChild<QLabel*>("instructionLabel");

    // Выбираем режим появления фигуры
    modeComboBox->setCurrentIndex(2);

    // Начинаем игру
    startButton->click();

    QVERIFY(instructionLabel->text().contains("круга"));
    QVERIFY(statusLabel->text().contains("Следите за экраном"));

    // Ждем немного
    simulateDelay(100);
}

void ReactionTrainerTest::testNumberMemoryMode()
{
    ReactionTrainer trainer;

    QComboBox* modeComboBox = trainer.findChild<QComboBox*>("modeComboBox");
    QPushButton* startButton = trainer.findChild<QPushButton*>("startButton");
    QPushButton* reactionButton = trainer.findChild<QPushButton*>("reactionButton");
    QLabel* statusLabel = trainer.findChild<QLabel*>("statusLabel");
    QLabel* instructionLabel = trainer.findChild<QLabel*>("instructionLabel");

    // Выбираем режим запоминания чисел
    modeComboBox->setCurrentIndex(3);

    // Начинаем игру
    startButton->click();

    QVERIFY(instructionLabel->text().contains("Запомните"));
    QVERIFY(statusLabel->text().contains("Запомните число"));

    // Ждем немного
    simulateDelay(100);
}

void ReactionTrainerTest::testEarlyClick()
{
    ReactionTrainer trainer;

    QComboBox* modeComboBox = trainer.findChild<QComboBox*>("modeComboBox");
    QPushButton* startButton = trainer.findChild<QPushButton*>("startButton");
    QPushButton* reactionButton = trainer.findChild<QPushButton*>("reactionButton");
    QLabel* statusLabel = trainer.findChild<QLabel*>("statusLabel");

    // Выбираем режим светофора
    modeComboBox->setCurrentIndex(0);

    // Начинаем игру
    startButton->click();

    // Сразу нажимаем кнопку реакции (слишком рано)
    reactionButton->click();

    // Ждем обновления состояния
    simulateDelay(100);

    // Проверяем, что игра отреагировала на ранний клик
    QVERIFY(statusLabel->text().contains("Слишком рано") ||
            !reactionButton->isEnabled());
}

void ReactionTrainerTest::testScoreTracking()
{
    ReactionTrainer trainer;

    QComboBox* modeComboBox = trainer.findChild<QComboBox*>("modeComboBox");
    QPushButton* startButton = trainer.findChild<QPushButton*>("startButton");
    QLabel* bestScoreLabel = trainer.findChild<QLabel*>("bestScoreLabel");

    // Проверяем начальное состояние лучшего счета
    QVERIFY(bestScoreLabel->text().contains("--"));

    // Меняем режимы
    modeComboBox->setCurrentIndex(0);
    QVERIFY(bestScoreLabel->text().contains("--"));

    modeComboBox->setCurrentIndex(1);
    QVERIFY(bestScoreLabel->text().contains("--"));
}

QTEST_MAIN(ReactionTrainerTest)
#include "reaction_tests.moc"

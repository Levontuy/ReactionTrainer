#include "ReactionTrainer.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    ReactionTrainer trainer;
    trainer.show();

    return app.exec();
}

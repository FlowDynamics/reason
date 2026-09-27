#include "neuralnetwork.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    NeuralNetwork w;
    w.show();

    return a.exec();
}

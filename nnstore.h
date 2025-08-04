#ifndef NNSTORE_H
#define NNSTORE_H

#include <QString>

class NeuralNetwork;

class NNStore
{
public:
    NNStore();
    static bool save(NeuralNetwork* nn, const QString& path);
    static NeuralNetwork* load(const QString& path);

};

#endif // NNSTORE_H

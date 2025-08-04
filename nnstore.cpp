#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>

#include "nnstore.h"
#include "nn.h"

NNStore::NNStore() {

}


bool NNStore::save(NeuralNetwork *nn, const QString &path)
{
    QFile file(path);
    if(!file.open(QIODevice::ReadWrite)) {
        qDebug() << "File open error" << path;
        return false;
    }

    QJsonObject obj;
    obj["inputs"] = nn->mNumInputs;
    obj["outputs"] = nn->mNumOutputs;
    obj["layers"] = nn->mNumLayers;
    obj["layersize"] = nn->mNumPerLayer;

    QJsonArray narr;
    for( Neuron& n : nn->mNetwork ) {

        QJsonArray darr;
        for( Dendride& d : n.dendrides() ) {
            darr.append(d.weight());
        }

        QJsonObject objn;
        objn["bias"] = n.bias();
        objn["dendrides"] = darr;

        narr.append( objn );
    }

    obj["neurons"] = narr;

    QJsonDocument jdoc(obj);

    QString str = jdoc.toJson();

    if( static_cast<int>(str.length()) != static_cast<int>(file.write(str.toLatin1())) ) {
        qDebug() << "Error saving: " << path;
        return false;
    }

    qDebug() <<"File saved:" << path;
    return true;
}

NeuralNetwork *NNStore::load(const QString &path)
{
    QFile file(path);
    if(!file.open(QIODevice::ReadOnly)) {
        qDebug() << "File open error" << path;
        return nullptr;
    }

    QByteArray data = file.readAll();
    QJsonDocument jdoc = QJsonDocument::fromJson(data);
    if( jdoc.isNull() || jdoc.isEmpty() ) {
        qDebug() << "File read error" << path;
        return nullptr;
    }

    QJsonObject obj = jdoc.object();
    int numInputs = obj["inputs"].toInt();
    int numOutputs = obj["outputs"].toInt();
    int numLayers = obj["layers"].toInt();
    int numPerLayer = obj["layersize"].toInt();

    NeuralNetwork* nn = new NeuralNetwork(numInputs, numOutputs, numLayers, numPerLayer );

    QJsonArray arrn = obj["neurons"].toArray();

    for(auto ia = 0; ia < arrn.count(); ia ++) {
        QJsonObject objn = arrn[ia].toObject();
        Neuron& n = nn->mNetwork[ia];
        n.setBias( objn["bias"].toDouble() );

        QJsonArray arrd = objn["dendrides"].toArray();
        for(auto id = 0; id < arrn.count(); ia ++) {
            DATA weight = arrd[id].toDouble();
            n.dendride(id).setWeight(weight);
        }
    }

    return nn;
}


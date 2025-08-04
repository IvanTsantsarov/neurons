#include "nn.h"

// Itterate all neurons
void NeuralNetwork::initNeurons(int srcOffset, int srcCount, int dstOffset, int dstCount )
{
    auto srcStart = srcOffset;
    auto srcEnd = srcOffset + srcCount;
    auto dstStart = dstOffset;
    auto dstEnd = dstOffset + dstCount;

    for( auto dst = dstStart; dst < dstEnd; dst ++) {
        Neuron& dstNeuron = mNetwork[dst];
        dstNeuron.init(srcCount);
        for( auto src = srcStart; src < srcEnd; src ++) {
            Neuron* srcNeuron = &mNetwork[src];
            dstNeuron.dendride(src - srcOffset).init(srcNeuron);
        }
    }
}


// void NeuralNetwork::itterateNeurons(int srcOffset, int srcCount, int dstOffset, int dstCount, ItterateNeuronsCallback callback )

NeuralNetwork::NeuralNetwork(int numInputs, int numOutputs, int numLayers, int numPerLayer) {
    mNumInputs = numInputs;
    mNumOutputs = numOutputs;
    mNumPerLayer = numPerLayer;
    mNumLayers = numLayers;
    mNumInLayers = mNumPerLayer * mNumLayers;
    mNumAll = mNumInputs + mNumOutputs + mNumInLayers;

    mNetwork.alloc(mNumAll);
    mInputsIndex = 0;
    mLayersIndex = mNumInputs;
    mOutputsIndex = mNumInputs + mNumInLayers;


    int srcIndex = mInputsIndex;
    int srcCount = mNumInputs;

    // init neurons in layers
    for ( auto layer = 0; layer < mNumLayers; layer ++) {

        int dstIndex = layerIndex(layer);
        initNeurons(srcIndex, srcCount, dstIndex, mNumPerLayer );

        // if it's after the first layer - get data from the previous layer
        srcCount = mNumPerLayer;
        srcIndex = dstIndex;
    }

    // init neurons in the output layer
    initNeurons(srcIndex, srcCount, mOutputsIndex, mNumOutputs);

}

void NeuralNetwork::clear()
{
    for( auto i = 0; i < mNumAll; i++ ) {
        mNetwork[i].clearData();
    }
}

int NeuralNetwork::result()
{
    return 0;
}

void NeuralNetwork::train(const DATA *inputData, const Array<DATA>& expectedOutput)
{
    for( auto i = 0; i < mNumInputs; i++ ) {
        input(i).setData(inputData[i]);
    }

    // buzz neurons in layers
    for ( auto il = 0; il < mNumLayers; il ++) {
        for ( auto in = 0; in < mNumPerLayer; in ++) {
            layer(il, in).buzz();
        }
    }

    // buzz neurons in output layer
    for ( auto i = 0; i < mNumOutputs; i ++) {
        output(i).buzz();
    }

    // backpropagate output and hidden layers will backpropagate recursively
    for ( auto i = 0; i < mNumOutputs; i ++) {
        DATA gradient = 2.0 * ( expectedOutput[i] - output(i).data() );
        output(i).backprop(gradient);
    }

    mIsTrained = true;
}

void NeuralNetwork::train(const DATA *inputData, int resultIndex)
{
    Array<DATA> ar(mNumOutputs, DATA_NULL);
    ar[resultIndex] = DATA_FULL;
    train(inputData, ar);
}


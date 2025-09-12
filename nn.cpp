#include "nn.h"

// Itterate all neurons
void NeuralNetwork::initNeurons(int srcOffset, int srcCount,
                                int dstOffset, int dstCount,
                                Neuron::Type dstType, INDEX dstLayer = 0 )
{
    auto srcStart = srcOffset;
    auto srcEnd = srcOffset + srcCount;
    auto dstStart = dstOffset;
    auto dstEnd = dstOffset + dstCount;

    for( auto dst = dstStart; dst < dstEnd; dst ++) {
        Neuron& dstNeuron = mNetwork[dst];
        dstNeuron.init(srcCount, dstType, dst - dstStart, dstLayer );
        for( auto src = srcStart; src < srcEnd; src ++) {
            Neuron* srcNeuron = &mNetwork[src];
            DATA initWeight = rndWeight(srcCount);
            dstNeuron.dendride(src - srcOffset).init(srcNeuron, initWeight );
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

    init();
}

void NeuralNetwork::init()
{
    for ( auto ii = 0; ii < mNumInputs; ii ++) {
        input(ii).init(0, Neuron::Input, ii);
    }

    int srcIndex = mInputsIndex;
    int srcCount = mNumInputs;

    // init neurons in layers
    for ( auto layer = 0; layer < mNumLayers; layer ++) {

        int dstIndex = layerIndex(layer);
        initNeurons(srcIndex, srcCount, dstIndex, mNumPerLayer, Neuron::Hidden, layer );

        // if it's after the first layer - get data from the previous layer
        srcCount = mNumPerLayer;
        srcIndex = dstIndex;
    }

    // init neurons in the output layer
    initNeurons(srcIndex, srcCount, mOutputsIndex, mNumOutputs, Neuron::Output, 0 );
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

void NeuralNetwork::fillAndBuzz(const DATA *inputData)
{
    for( auto i = 0; i < mNumInputs; i++ ) {
        input(i).setData(inputData[i]);
    }

    // buzz neurons in layers
    for ( auto il = 0; il < mNumLayers; il ++) {
        for ( auto in = 0; in < mNumPerLayer; in ++) {
            hidden(il, in).buzz();
        }
    }

    // buzz neurons in output layer
    for ( auto i = 0; i < mNumOutputs; i ++) {
        output(i).buzz();
    }
}


void NeuralNetwork::train(const DATA *inputData, const Array<DATA>& expectedOutput)
{
    init();

    fillAndBuzz( inputData );

    // backpropagate output and hidden layers will backpropagate recursively
    for ( auto i = 0; i < mNumOutputs; i ++) {
        DATA gradient = 2.0 * ( expectedOutput[i] - output(i).data() );
        output(i).backprop(gradient);
    }
}

void NeuralNetwork::train(const DATA *inputData, int resultIndex)
{
    Array<DATA> ar(mNumOutputs, DATA_NULL);
    ar[resultIndex] = DATA_FULL;
    train(inputData, ar);
}

int NeuralNetwork::guess(const DATA *inputData)
{
    fillAndBuzz( inputData );

    DATA maxValue = 0.0f;
    int resultIndex = 0;
    for( auto i = 0; i < mNumOutputs; i ++) {
        DATA d = output(i).data();
        if(  d > maxValue ) {
            maxValue = d;
            resultIndex = i;
        }
    }

    return resultIndex;
}



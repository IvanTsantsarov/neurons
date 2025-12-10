#include "nn.h"
#include "tools.h"


VTYPE NeuralNetwork::activate(Neuron* n, INDEX from )
{
    VTYPE sum = VALUE_NULL;
    int count = n->weights().count();
    for( auto i = 0; i < count; i ++) {
        sum += n->w(i) * neuron(i + from).valueOut();
    }

    n->activate(sum);
    return n->value();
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
    // init input neurons
    for ( auto ii = 0; ii < mNetwork.count(); ii ++) {
        input(ii).init();
    }

    // init hidden neurons
    for ( auto li = 0; li < mNumLayers; li ++) {
        int wCount = li ? mNumPerLayer : mNumInputs;
        for ( auto ni = 0; ni < mNumPerLayer; ni ++) {
            hidden(li, ni).init(wCount);
        }
    }

    // init neurons in the output layer
    for ( auto ni = 0; ni < mNumOutputs; ni ++) {
        output(ni).init(mNumPerLayer);
    }
}

int NeuralNetwork::result()
{
    return 0;
}


void NeuralNetwork::propagate(const VTYPE *inputData)
{
    // fill values in input layer
    for( auto i = 0; i < mNumInputs; i++ ) {
        input(i).setValue(inputData[i]);
    }

    // activate neurons in layers
    for ( auto il = 0; il < mNumLayers; il ++) {
        int from = il ? layerIndex(il-1) : mInputsIndex;
        for ( auto in = 0; in < mNumPerLayer; in ++) {
            activate( &hidden(il, in), from);
        }
    }

    // activate neurons in output layer
    int from = layerIndex(mNumLayers-1);
    for ( auto i = 0; i < mNumOutputs; i ++) {
        activate( &output(i), from );
    }
}

void NeuralNetwork::backpropagate(const Array<VTYPE>& expectedOutput)
{
    // backpropagate output and last hidden layer
    for ( auto indexOutput = 0; indexOutput < mNumOutputs; indexOutput ++) {
        VTYPE outValue = expectedOutput[indexOutput] - output(indexOutput).value();
        VTYPE err =  outValue * outValue;

        for ( auto indexLayer = mNumLayers - 1; indexLayer >= 0; indexLayer --) {
            for ( auto indexHidden = 0; indexHidden < mNumPerLayer; indexHidden ++) {
                hidden(indexLayer, indexHidden).backpropagate(err);
            }
        }
    }

}


void NeuralNetwork::train(const VTYPE *inputData, const Array<VTYPE>& expectedOutput)
{
    propagate( inputData );
    backpropagate( expectedOutput );
}

void NeuralNetwork::train(const VTYPE *inputData, int resultIndex)
{
    Array<VTYPE> ar(mNumOutputs, VALUE_NULL);
    ar[resultIndex] = VALUE_FULL;
    train(inputData, ar);
}

int NeuralNetwork::guess(const VTYPE *inputData)
{
    propagate( inputData );

    VTYPE maxValue = -INFINITY;
    int resultIndex = 0;
    for( auto i = 0; i < mNumOutputs; i ++) {
        VTYPE d = output(i).value();
        if(  d > maxValue ) {
            maxValue = d;
            resultIndex = i;
        }
    }

    return resultIndex;
}



void Neuron::init(int weightsCount) {
    if( weightsCount  ) {
        mW.alloc(weightsCount );
        for( auto wi = 0; wi < mW.count(); wi ++) {
            mW[wi] = rnd(-VALUE_INIT, VALUE_INIT);
        }
    }

    mValue = rnd(-VALUE_INIT, VALUE_INIT);
}

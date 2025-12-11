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
    for ( auto ii = 0; ii < mNumInputs; ii ++) {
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

void NeuralNetwork::updateWeights(Neuron &n, INDEX from)
{
    int wCount = n.weights().count();
    for (int iw = 0; iw < wCount; iw++) {
        n.updateW(iw, neuron(from + iw).valueOut());
    }
}


void NeuralNetwork::backpropagate(const Array<VTYPE>& expectedOutput)
{
    // Calculate delta for output neurons from expected output
    for( auto io = 0; io < mNumOutputs; io ++ ) {
        output(io).calcDelta(expectedOutput[io], true);
    }

    // Calculate delta for hidden neurons
    for (int layer = mNumLayers - 1; layer >= 0; --layer) {

        int nextLayer = layer + 1;
        bool isLastHidden = layer == (mNumLayers - 1);

        for (int hi = 0; hi < mNumPerLayer; hi++ ) {

            VTYPE sum = 0;
            int weightsCount = isLastHidden ? mNumOutputs : mNumPerLayer;

            for (int wi = 0; wi < weightsCount; wi++) {
                 sum += isLastHidden ? output(wi).getDeltaW(hi) : hidden(nextLayer, wi).getDeltaW(hi);
             }

             hidden(layer, hi).calcDelta(sum);
         }
    }

    // Update weights for output neurons
    int lastHiddenStart = layerIndex(mNumLayers - 1);
    for (int io = 0; io < mNumOutputs; io++) {
        updateWeights( output(io), lastHiddenStart );
    }

    // Update weights for hidden neurons
    for (int layer = mNumLayers - 1; layer >= 0; layer--) {
        int prevStart = layer ? layerIndex(layer - 1) : mInputsIndex;
        for (int ih = 0; ih < mNumPerLayer; ih++) {
            updateWeights( hidden(layer, ih), prevStart );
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

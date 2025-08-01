#include "nn.h"


void NeuronNetwork::clear()
{
    for( auto i = 0; i < mNumAll; i++ ) {
        mNetwork[i].clear();
    }
}

int NeuronNetwork::result()
{
    int index = 255;
    WEIGHT wmax = 0;
    for( auto i = 0; i < mNumAll; i++ ) {
        if( mNetwork[i].w() <= wmax ) {
            continue;
        }
        wmax = mNetwork[i].w();
        index = i;
    }

    return index;
}


// buzz all neurons in the dst layer from src layer
void NeuronNetwork::buzz(Neuron *src, int srcCount, Neuron *dst, int dstCount)
{
    for( auto dstIndex = 0; dstIndex < dstCount; dstIndex ++) {
        Neuron& dstNeuron = dst[dstIndex];
        for( auto srcIndex = 0; srcIndex < srcCount; srcIndex ++) {
            // buzz the destination neuron with the source one
            dstNeuron.buzz( src[srcIndex] );
        }
    }
}

void NeuronNetwork::average()
{
    int count = mNumAll - mNumInputs;
    Neuron* end = mLayers + count;
    for( auto n = mLayers; n < end; n ++ ) {
        n->average();
    }
}

NeuronNetwork::NeuronNetwork(int numInputs, int numOutputs, int numLayers, int numPerLayer) {
    mNumInputs = numInputs;
    mNumOutputs = numOutputs;
    mNumPerLayer = numPerLayer;
    mNumLayers = numLayers;
    mNumInLayers = mNumPerLayer * mNumLayers;
    mNumAll = mNumInputs + mNumOutputs + mNumInLayers;

    mNetwork = new Neuron[mNumAll];
    mInputs = mNetwork;
    mLayers = &mNetwork[mNumInputs];
    mOutputs = &mNetwork[mNumInputs + mNumInLayers];

    for( auto i = 0; i < mNumInLayers; i ++) {
        if( 0 == i ) {
            mLayers[i].init(0, mNumInputs);
        }else {
            mLayers[i].init(0, mNumPerLayer);
        }
    }

    for( auto i = 0; i < mNumOutputs; i ++) {
        mOutputs[i].init(0, mNumPerLayer);
    }
}


void NeuronNetwork::educate(const WEIGHT* w, int resultIndex)
{
    for( auto i = 0; i < mNumInputs; i++ ) {
        mInputs[i].init( w[i] );
    }

    Neuron* src = mInputs;
    int srcCount = mNumInputs;

    // buzz neurons in layers
    for ( auto layerIndex = 0; layerIndex < mNumLayers; layerIndex ++) {

        // buzz all neurons in the current layer
        buzz(src, srcCount, layer(layerIndex), mNumPerLayer);

        // if it's after the first layer - get data from the previous layer
        srcCount = mNumPerLayer;
        src = layer(layerIndex);
    }

    // buzz neurons in the output layer
    buzz(src, srcCount, mOutputs, mNumOutputs);

    // average
    average();

    // backpropagate
    // TODO:

}

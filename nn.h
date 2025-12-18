#ifndef NN_H
#define NN_H

// #include <cstdint>
#include <QString>
#include "array.h"
#include <cmath>

#define EULER_NUMBER_F 2.71828182846

typedef float VTYPE;
typedef Array<VTYPE> ArrayData;
typedef int INDEX;
#define VALUE_NULL 0.0f
#define VALUE_INIT 0.5f
#define VALUE_FULL 1.0f
#define LEARNING_RATE 0.01f

#define VALUE_ACTIVE 0.8f

class Neuron;

static inline VTYPE rndWeight(int allNeuronsCount) {
    VTYPE limit = sqrtf( 6.0f / allNeuronsCount );
    return (static_cast<VTYPE>(rand()) / static_cast<VTYPE>(RAND_MAX)) * 2.0f * limit - limit;
}


static inline VTYPE rnd(VTYPE valMin, VTYPE valMax) {
    return valMin + (valMax-valMin) * (static_cast<VTYPE>(rand()) / static_cast<VTYPE>(RAND_MAX));
}

static inline VTYPE rndInt(int valMin, int valMax) {
    return valMin + (valMax-valMin) * rand() / RAND_MAX;
}


class Neuron {
public:

private:
    Array<VTYPE> mW;
    VTYPE mValueNet = VALUE_INIT;
    VTYPE mValueOut = VALUE_INIT;      // pre-activation sum
    VTYPE mDelta = VALUE_INIT;      // pre-activation sum

    // VTYPE mBias = VALUE_INIT;

public:

    void init( int weightsCount = 0  );

    inline VTYPE net(){ return mValueNet; }
    inline VTYPE out(){ return mValueOut; }
    inline VTYPE dNet_dOut(){ return mValueOut * (1 - mValueOut);}
    inline VTYPE dNet_dW(){ return mValueOut;}
    inline VTYPE dE_dOut(){ return mValueOut;}

    inline void calcDelta(VTYPE value, bool isOutput = false)
    {
        mDelta = dNet_dOut() * (isOutput ? mValueOut - value : value);
    }
    inline VTYPE getDeltaW(int wIndex) { return mDelta * mW[wIndex]; }
    inline VTYPE delta(){ return mDelta; }
    inline void setValue(VTYPE newValue)
    {
        mValueNet = newValue;
        mValueOut = newValue;
    }
//    inline VTYPE bias(){ return mBias; }
//    inline void setBias(VTYPE newBias) { mBias = newBias; }
    inline Array<VTYPE>& weights() {return mW;};
    inline VTYPE& w(int index) {return mW[index]; };

    // Sigmoid function
    inline void activate(VTYPE sum) {
//        mValue = sum + mBias;
        mValueNet = sum;
        mValueOut = 1.0f / (1.0f + expf(-mValueNet));
    }

    inline void updateW(int wIndex, VTYPE prevOut) {
        mW[wIndex] -= LEARNING_RATE * mDelta * prevOut;
    }
};

typedef void(*ItterateNeuronsCallback)(Neuron* src, Neuron* dst);

class NeuralNetwork
{
    friend class NNStore;
private:
    int mNumInputs = 0;
    int mNumOutputs = 0;
    int mNumPerLayer = 0;
    int mNumLayers = 0;
    int mNumInLayers = 0;
    int mNumAll = 0;

    Array<Neuron> mNetwork;

    int mInputsIndex, mLayersIndex, mOutputsIndex;

    inline int layerIndex(int index){ return mLayersIndex + index * mNumPerLayer; }

    void initNeurons(int srcOffset, int srcCount,
                     int dstOffset, int dstCount,
                     INDEX dstLayer );

    void activate(Neuron* n, INDEX from);
    void updateWeights(Neuron& n, INDEX from);

    void propagate(const VTYPE* inputData);
    void backpropagate(const Array<VTYPE> &expectedOutput);

public:
    NeuralNetwork(int numInputs, int numOutputs, int numLayers, int numPerLayer );

    void init();

    inline int inputsCount() { return mNumInputs; }
    inline int outputsCount() { return mNumOutputs; }
    inline int layersCount() { return mNumLayers; }
    inline int perLayerCount() { return mNumPerLayer; }

    int result();

    Neuron& neuron(int index) { return mNetwork[index]; }

    inline Neuron& input(int index){ return mNetwork[mInputsIndex + index]; }
    inline Neuron& output(int index){ return mNetwork[mOutputsIndex + index]; }
    inline Neuron& hidden(int indexLayer, int indexNeuron){ return mNetwork[layerIndex(indexLayer) + indexNeuron]; }


    void train(const VTYPE* inputData, const Array<VTYPE>& expectedOutput);
    void train(const VTYPE* inputData, int resultIndex );

    int guess(const VTYPE* inputData);
};

#endif // NN_H

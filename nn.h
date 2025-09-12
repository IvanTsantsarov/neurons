#ifndef NN_H
#define NN_H

// #include <cstdint>
#include <QString>
#include "array.h"
#include <cmath>

#define EULER_NUMBER_F 2.71828182846

typedef float DATA;
typedef Array<DATA> ArrayData;
typedef int INDEX;
#define DATA_NULL 0.0f
#define DATA_INIT 0.5f
#define DATA_FULL 1.0f
#define LEARNING_RATE 0.1f

class Neuron;

static inline DATA rndWeight(int allNeuronsCount) {
    DATA limit = sqrtf( 6.0f / allNeuronsCount );
    return (static_cast<DATA>(rand()) / static_cast<DATA>(RAND_MAX)) * 2.0f * limit - limit;
}


static inline DATA rnd(DATA valMin, DATA valMax) {
    return valMin + valMax * (static_cast<DATA>(rand()) / static_cast<DATA>(RAND_MAX));
}

class Dendride {
    DATA mWeight = DATA_INIT;
    Neuron* mNeuron = nullptr;
public:
    inline void init(Neuron* newNeuron, DATA newWeight ) {
        mNeuron = newNeuron;
        mWeight = newWeight;
    }

    inline DATA buzz();
    inline Neuron* neuron(){ return mNeuron; }
    inline DATA weight(){ return mWeight; }
    inline void setWeight(DATA w){ mWeight = w; }
    inline void updateWeight(DATA gradient) { mWeight -= gradient; }
};


class Neuron {
public:
    typedef enum EnumType {
        None = 0,
        Input = 1,
        Hidden = 2,
        Output = 3
    } Type;

private:
    Array<Dendride> mDendrides;
    DATA mData = DATA_INIT;
    DATA mDataPre = DATA_INIT;      // pre-activation sum
    DATA mBias = DATA_INIT;
    INDEX mLayer = 0;
    INDEX mIndex = 0;
    Type mType = None;
    bool mActive = false;

public:

    void init( int dendridesCount, Type t, INDEX i, INDEX l = 0 ) {
        if( dendridesCount ) {
            mDendrides.alloc(dendridesCount);
        }
        mType = t;
        mIndex = i;
        mLayer = l;
    }

    inline DATA data(){ return mData; }
    inline DATA bias(){ return mBias; }

    inline void setData(DATA newData) { mData = newData; }
    inline void setBias(DATA newBias) { mBias = newBias; }
    inline Array<Dendride>& dendrides() {return mDendrides;};
    inline Dendride& dendride(int index) {return mDendrides[index]; };

    inline void clearData() { mData = DATA_INIT; }
    inline void clear() { mData = DATA_INIT; mBias = DATA_INIT; }
    inline bool active(){ return mActive; }

    static inline DATA activation(DATA d) {
        // return erf(d);
        // return (1.0f / (1.0f + powf(EULER_NUMBER_F, -d)));
        return 1.0f / (1.0f + expf(-d));
    }

    static inline DATA activation_derivative(DATA d) {
        // return erf(d);
        return d * (1.0f - d);
    }


    void buzz() {
        mDataPre = DATA_NULL;
        for(Dendride& d : mDendrides) {
            mDataPre += d.buzz();
        }

        mDataPre += mBias;
        mData = activation(mDataPre);
    }

    void backprop(DATA inval) {

        // inval = dL/da for this neuron
        DATA gradient = inval * activation_derivative(mData); // dL/dz

        // Update bias
        mBias -= gradient * LEARNING_RATE;

        for (Dendride& d : mDendrides) {
            Neuron* src = d.neuron();

            // Save old weight for backprop
            DATA oldWeight = d.weight();

            // Gradient w.r.t. weight: dL/dw = dL/dz * a_prev
            DATA delta = gradient * src->data();

            // Update weight (subtract LR * gradient)
            d.updateWeight(delta * LEARNING_RATE);

            // Propagate error backward using old weight
            src->backprop(gradient * oldWeight);
        }
    }
};

inline DATA Dendride::buzz()
{
    return mNeuron->data() * mWeight;
}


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

    void initNeurons(int srcOffset, int srcCount, int dstOffset, int dstCount,
                     Neuron::Type dstType, INDEX dstLayer );

    void fillAndBuzz(const DATA* inputData);

public:
    NeuralNetwork(int numInputs, int numOutputs, int numLayers, int numPerLayer );

    void init();

    inline int inputsCount() { return mNumInputs; }
    inline int outputsCount() { return mNumOutputs; }
    inline int layersCount() { return mNumLayers; }
    inline int perLayerCount() { return mNumPerLayer; }

    void clear();
    int result();

    Neuron& neuron(int index) { return mNetwork[index]; }

    inline Neuron& input(int index){ return mNetwork[mInputsIndex + index]; }
    inline Neuron& output(int index){ return mNetwork[mOutputsIndex + index]; }
    inline Neuron& hidden(int indexLayer, int indexNeuron){ return mNetwork[layerIndex(indexLayer) + indexNeuron]; }


    void train(const DATA* inputData, const Array<DATA>& expectedOutput);
    void train(const DATA* inputData, int resultIndex );

    int guess(const DATA* inputData);
};

#endif // NN_H

#ifndef NN_H
#define NN_H

#include <cstdint>

typedef uint8_t WEIGHT;
typedef uint32_t SUM;
#define NEURON_THRESHOLD 127

class Neuron
{
    WEIGHT mWeight = 0;
    SUM mSum = 0;
    int mNumSubscribers = 0;

public:

    inline WEIGHT w(){ return mWeight; }
    inline void clear(){ mWeight = 0; }
    void init(WEIGHT weight, int numSubscribers = 0)
    {
        mWeight = weight;
        if( numSubscribers ) {
            mNumSubscribers = numSubscribers;
        }
    }

    // inline void buzz(const Neuron& n){ mWeight = (mWeight + n.mWeight) >> 1; }
    inline void buzz(const Neuron& n){ mSum += n.mWeight; }
    inline void average(){ mWeight = mSum / mNumSubscribers; }
    inline bool active(){ return mWeight > NEURON_THRESHOLD; }
};

class NeuronNetwork
{
private:
    int mNumInputs = 0;
    int mNumOutputs = 0;
    int mNumPerLayer = 0;
    int mNumLayers = 0;
    int mNumInLayers = 0;
    int mNumAll = 0;

    Neuron* mNetwork = nullptr;

    Neuron *mInputs, *mLayers, *mOutputs;

    Neuron* layer(int index){ return mInputs + index * mNumPerLayer; }

    void buzz(Neuron* src, int srcCount, Neuron* dst, int dstCount);
    void average();

public:
    NeuronNetwork(int numInputs, int numOutputs, int numLayers, int numPerLayer );

    virtual ~NeuronNetwork() {
        delete [] mNetwork;
    }

    inline int inputsCount() { return mNumInputs; }

    void clear();
    int result();
    void educate(const WEIGHT *w, int resultIndex );

    Neuron& operator [] (int index) { return mNetwork[index]; }

};

#endif // NN_H

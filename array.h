#ifndef ARRAY_H
#define ARRAY_H

#ifdef QT_DEBUG
    #include <cassert>
#endif

template <typename T>
class Array {
    T* mData = nullptr;
    T* mDataEnd = nullptr;
    int mCount = 0;
public:
    void free() {
        if( !mData ) {
            return;
        }

        delete [] mData;
        mData = nullptr;
        mCount = 0;
    }

    void alloc(int newCount) {
        free();
        mCount = newCount;
        mData = new T[newCount];
        mDataEnd = mData + mCount;
    }

    Array(){ }

    Array(int num) {
        alloc(num);
    }

    Array(int num, const T& value ) {
        alloc(num);
        for( auto i = 0; i < num; i ++) {
            mData[i] = value;
        }
    }

    ~Array() {
        free();
    }

    inline int count() const {return mCount; }
    inline T* ptr(){ return mData; }

#ifdef QT_DEBUG
    inline T& operator [] (int index) {
        assert(index >= 0 && index < mCount);
        return mData[index];
    }
    inline T& operator [] (int index) const
    {
        assert(index >= 0 && index < mCount);
        return mData[index];
    }
#else
    inline T& operator [] (int index) { return mData[index]; }
    inline T& operator [] (int index) const  { return mData[index]; }
#endif

    inline operator T* () const  { return mData; }


    inline T* begin() { return mData; }
    inline T* end() { return mDataEnd; }
    inline T* begin() const { return mData; }
    inline T* end() const { return mDataEnd; }
};


#endif // ARRAY_H

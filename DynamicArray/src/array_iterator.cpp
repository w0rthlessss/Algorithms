#include "../headers/array.hpp"
#include <cassert>
#include <type_traits>

template<typename T>
template<bool isConst>
class Array<T>::_It final{
private:
    using Pointer = std::conditional_t<isConst, const T*, T*>;
    using Reference = std::conditional_t<isConst, const T&, T&>;

    Pointer data;
    int size_;
    int index;
    bool isReverse;

public:
    
    _It(Pointer data, int size, bool isReverse = false)
        : data(data), size_(size), index(isReverse ? size - 1 : 0), isReverse(isReverse) {}

    const T& get() const{
        assert(hasNext());

        return data[index];
    }

    void set(const T& value){
        static_assert(!isConst, "Cannot modify ConstIterator!");
        assert(hasNext());

        data[index] = value;
    }

    void next(){
        assert(hasNext());

        index += isReverse ? -1 : 1;
    }

    bool hasNext() const{
        return index >= 0 && index < size_;
    }

    //operators override

    _It& operator++() {
        next();
        return *this;
    }

    _It operator++(int){
        _It temp = *this;
        next();
        return temp;
    }

    Reference operator*() const{
        assert(hasNext());
        return data[index];
    }

};

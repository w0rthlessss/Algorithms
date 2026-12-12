#include "../headers/array.hpp"
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <new>
#include <utility>

template <typename T>
Array<T>::Array()
    : Array(kDefaultCapacity){}

template <typename T>
Array<T>::Array(int capacity)
{
    data = allocate(capacity);
    size_ = 0;
    capacity_ = capacity;
}

template <typename T>
Array<T>::Array(const Array& other){
    data = allocate(other.capacity_);
    size_ = 0;
    capacity_ = other.capacity_;

    try {
        for (; size_ < other.size_; ++size_) {
            new (data + size_) T(other.data[size_]);
        }
    } catch (...) {
        for (int i = 0; i < size_; ++i) {
            data[i].~T();
        }

        std::free(data);
        throw;
    }
}

template <typename T>
Array<T>::Array(Array&& other) noexcept{
    data = other.data;
    size_ = other.size_;
    capacity_ = other.capacity_;

    other.data = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template <typename T>
Array<T>::~Array(){
    for(int i = 0; i < size_; ++i)
        data[i].~T();

    std::free(data);
}

template <typename T>
Array<T>& Array<T>::operator=(Array other)
{
    swap(other);
    return *this;
}

template <typename T>
int Array<T>::insert(const T& value){
    return insert(size_, value);
}

template <typename T>
int Array<T>::insert(int index, const T& value){
    assert(index >= 0 && index <= size_);
    T temp{value};
    if(size_ == capacity_) 
        grow();
    int i = size_;

    try{
        for(; i > index; --i)
        {
            new(data + i) T(std::move_if_noexcept(data[i-1]));
            data[i-1].~T();
        }

        new(data + index) T(std::move_if_noexcept(temp));
    } catch(...){
        for(int j = i + 1; j < size_; ++j)
            data[j].~T();
        size_ = i;
        throw;
    }

    ++size_;
    return index;
}

template <typename T>
void Array<T>::remove(int index){
    assert(index >=0 && index < size_);

    data[index].~T();
    int i = index;

    try{
        for(;i < size_ - 1; ++i){
            new(data + i) T(std::move_if_noexcept(data[i+1]));
            data[i+1].~T();
        }
    }catch(...){
        for(int j = i + 1; j < size_; ++j)
            data[j].~T();
        size_ = i;
        throw;
    }

    --size_;
}

template <typename T>
const T& Array<T>::operator[](int index) const{
    assert(index >= 0 && index < size_);

    return data[index];
}

template <typename T>
T& Array<T>::operator[](int index){

    assert(index >= 0 && index < size_);

    return data[index];
}

template <typename T>
int Array<T>::size() const {
    return size_;
}


template <typename T>
typename Array<T>::Iterator Array<T>::iterator(){
    return Iterator(data, size_);
}


template <typename T>
typename Array<T>::ConstIterator Array<T>::iterator() const{
    return ConstIterator(data, size_);
}


template <typename T>
typename Array<T>::Iterator Array<T>::reverseIterator() {
    return Iterator(data, size_, true);
}


template <typename T>
typename Array<T>::ConstIterator Array<T>::reverseIterator() const {
    return ConstIterator(data, size_, true);
}

template <typename T>
T* Array<T>::allocate(int capacity){
    if(capacity < 0)
        throw std::bad_array_new_length();
    
    else if(capacity == 0)
        return nullptr;
        
    else if(capacity > std::numeric_limits<int>::max())
        throw std::bad_alloc();

    T* data = static_cast<T*>(std::malloc(static_cast<std::size_t>(capacity) * sizeof(T)));

    if(data == nullptr)
        throw std::bad_alloc();

    return data;
}

template <typename T>
void Array<T>::grow(){
    if(capacity_ > (std::numeric_limits<int>::max() >> kGrowthFactorBitShift))
        throw std::bad_alloc();

    int newCapacity = capacity_ == 0 ? 1 : capacity_ <<  kGrowthFactorBitShift;
    
    T* newReserved = allocate(newCapacity);

    int i = 0;
    try{
        for(; i < size_; ++i)
            new (newReserved + i) T(std::move_if_noexcept(data[i]));
    } catch(...){
        for(int j = 0; j < i; ++j)
            newReserved[j].~T();
        
        std::free(newReserved);
        throw;
    }

    for(int j = 0; j < size_; ++j)
        data[j].~T();

    std::free(data);
    data = newReserved;
    capacity_ = newCapacity;
}

template <typename T>
void Array<T>::swap(Array<T> &other) noexcept{
    std::swap(data, other.data);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

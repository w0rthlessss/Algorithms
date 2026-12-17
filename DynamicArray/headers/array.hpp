#ifndef ARRAY_HPP
#define ARRAY_HPP

template <typename T>
class Array final
{
private:

    static constexpr int kDefaultCapacity = 32;
    static constexpr int kGrowthFactorBitShift = 1;

    T* data = nullptr;
    int size_ = 0;
    int capacity_ = 0;

    static T* allocate(int capacity);
    void grow();
    void swap(Array& other) noexcept;

public:

    template<bool isConst>
    class _It;
    
    using Iterator = _It<false>;
    using ConstIterator = _It<true>;

    Array();
    explicit Array(int capacity);
    Array(const Array& other);
    Array(Array&& other) noexcept;

    ~Array();

    Array& operator=(Array other);

    int insert(const T& value);
    int insert(int index, const T& value);

    void remove(int index);

    const T& operator[](int index) const;
    T& operator[](int index);

    int size() const;

    Iterator iterator();
    ConstIterator iterator() const;

    Iterator reverseIterator();
    ConstIterator reverseIterator() const;

    
};
#include "../src/array_iterator.cpp"
#include "../src/array.cpp"

#endif // ARRAY_HPP
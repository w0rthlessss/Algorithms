#include <iostream>

#include "../headers/array.hpp"

int main() {
    Array<int> array;

    for (int i = 0; i < 10; ++i) {
        array.insert(i + 1);
    }

    for (int i = 0; i < array.size(); ++i) {
        array[i] *= 2;
    }

    std::cout << "Forward iteration:\n";

    for (auto it = array.iterator(); it.hasNext(); it.next()) {
        std::cout << it.get() << ' ';
    }

    std::cout << '\n';

    std::cout << "Reverse iteration:\n";

    for (auto it = array.reverseIterator();
         it.hasNext(); it.next()) {
        std::cout << it.get() << ' ';
    }

    std::cout << '\n';

    return 0;
}
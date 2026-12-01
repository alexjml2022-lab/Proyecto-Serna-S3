#include "../src/heap.hpp"
#include <iostream>
#include <algorithm>

int main() {
    Heap<int, std::less<int>> h;                      // max-heap
    for (int x : {5, 1, 9, 3, 7, 2}) h.push(x);
    while (!h.empty()) {
        std::cout << h.top() << ' ';   // expect: 9 7 5 3 2 1
        h.pop();
    }
}

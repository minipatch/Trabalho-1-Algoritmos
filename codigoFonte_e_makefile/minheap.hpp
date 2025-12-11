#ifndef MINHEAP_HPP
#define MINHEAP_HPP

#include <iostream>
#include <vector>
#include <utility> // para std::pair

class MinHeap {
private:
    std::vector<std::pair<long long,int>> heap; // (distancia, vertice)

    void sobe(size_t i);

    void desce(size_t i);

public:
    MinHeap();

    void push(std::pair<long long,int> p);

    std::pair<long long,int> pop(); 
    
    bool empty() const;
};

#endif

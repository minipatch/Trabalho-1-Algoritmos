#include "minheap.hpp"
#include <stdexcept>

MinHeap::MinHeap() {}

// Retorna true se o heap estiver vazio
bool MinHeap::empty() const
{
    return heap.empty();
}

// Insere um par (distância, vértice) no heap e restaura a propriedade de heap mínimo
void MinHeap::push(std::pair<long long, int> p)
{
    heap.push_back(p);
    sobe(heap.size() - 1);
}

// Remove e retorna o menor elemento do heap (raiz)
std::pair<long long, int> MinHeap::pop()
{
    if (heap.empty())
    {
        throw std::runtime_error("pop() chamado em heap vazio");
    }
    std::pair<long long, int> ret = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty())
        desce(0);
    return ret;
}

// Move o elemento na posição i para cima até restaurar a propriedade de heap
void MinHeap::sobe(size_t i)
{
    while (i > 0)
    {
        size_t pai = (i - 1) / 2;
        if (heap[i].first < heap[pai].first)
        {
            std::swap(heap[i], heap[pai]);
            i = pai;
        }
        else
            break;
    }
}

// Move o elemento na posição i para baixo até restaurar a propriedade de heap
void MinHeap::desce(size_t i)
{
    size_t n = heap.size();
    while (true)
    {
        size_t esq = 2 * i + 1;
        size_t dir = 2 * i + 2;
        size_t menor = i;

        if (esq < n && heap[esq].first < heap[menor].first)
        {
            menor = esq;
        }
        if (dir < n && heap[dir].first < heap[menor].first)
        {
            menor = dir;
        }

        if (menor != i)
        {
            std::swap(heap[i], heap[menor]);
            i = menor;
        }
        else
            break;
    }
}

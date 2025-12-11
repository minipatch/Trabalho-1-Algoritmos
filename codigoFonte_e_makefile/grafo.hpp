#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <vector>
#include <iostream>
#include "minheap.hpp"

class Grafo
{
private:
    int _n, _m; // Vertices e Arestas

    // representação do nosso grafo
    std::vector<std::vector<std::pair<int,long long>>> grafo;

    // representação dos numeros das nossas ruas
    std::vector<std::vector<int>> Ruas;

    std::vector<int> RuasSalvas;


    std::vector<int> ruasCriticas;




public:
    Grafo(int n, int m);

    void adicionarArestas(int origem, int destino, long long peso, int numRua);

    void DijkstraPredecessores(int origem, std::vector<long long> &distancia);

    void printRuas(std::vector<long long> distancian, std::vector<long long> distancia0);

    void ruascristicas();

    void QuickSort(std::vector<int> &vetor, size_t inicio, size_t fim);

    size_t Particiona(std::vector<int> &vetor, size_t inicio, size_t fim);

    int MedianaDeTres(std::vector<int> &vetor, size_t inicio, size_t fim);

  void DFS_Tarjan(int u, int p, std::vector<std::vector<std::pair<int,int>>> &subG,
                    std::vector<int> &tin, std::vector<int> &low,
                    std::vector<bool> &visited, std::vector<int> &ruasCriticas, int &timer);
};

#endif

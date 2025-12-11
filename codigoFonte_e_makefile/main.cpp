#include <iostream>
#include <fstream>
#include "grafo.hpp"

int main()
{
    int n, m;
    std::cin >> n >> m;

    Grafo G(n, m);

    for (int i = 0; i < m; i++)
    {
        int a, b, c;
        std::cin >> a >> b >> c;
        a--; b--; 
        G.adicionarArestas(a, b, c, i + 1);
    }

    std::vector<long long> distancian;
    std::vector<long long> distancia0;

    G.DijkstraPredecessores(0,distancian);


    std::cout<<"Parte 1: ";
    std::cout<<distancian[n-1]<<std::endl;


    G.DijkstraPredecessores(n-1,distancia0);

    std::cout<<"Parte 2: ";

    G.printRuas(distancian,distancia0);


    std::cout<<std::endl;


    std::cout<<"Parte 3: ";
    G.ruascristicas();

    return 0;
}

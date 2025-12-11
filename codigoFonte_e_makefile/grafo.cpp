#include "grafo.hpp"
#include <limits>

// Construtor
Grafo::Grafo(int n, int m)
{
    this->_n = n;
    this->_m = m;
    this->grafo.resize(n);
    this->Ruas.resize(n);
}

// adiciona o peso na lista de adjacência e adiciona numeração daquela rua na lsita de adjacencia para numeração das ruas
void Grafo::adicionarArestas(int origem, int destino, long long peso, int numRua)
{
    grafo[origem].push_back({destino, peso});
    grafo[destino].push_back({origem, peso});

    Ruas[origem].push_back(numRua);
    Ruas[destino].push_back(numRua);
}

// Algoritmo Dijkstra para achar menor caminho de origem até destino
void Grafo::DijkstraPredecessores(int origem, std::vector<long long> &distancia)
{
    distancia.assign(_n, std::numeric_limits<long long>::max());
    distancia[origem] = 0;

    std::vector<int> predecessor(_n, -1);

    MinHeap heap;

    heap.push({0LL, origem});

    while (!heap.empty())
    {
        auto [dist, u] = heap.pop();

        if (dist > distancia[u])
        {
            continue;
        }

        for (size_t k = 0; k < grafo[u].size(); k++)
        {
            int v = grafo[u][k].first;
            long long peso = grafo[u][k].second;

            if (distancia[u] + peso < distancia[v])
            {
                distancia[v] = distancia[u] + peso;
                predecessor[v] = u;
                heap.push({distancia[v], v});
            }
        }
    }
}

// Verifica se cada aresta de u pertence a um caminho mínimo e a salva se pertencer, e depois imprime essas ruas.
void Grafo::printRuas(std::vector<long long> distancian, std::vector<long long> distancia0)
{
    std::vector<bool> ruaRepetida(_m + 1, false);

    RuasSalvas.clear();

    long long distMin = distancian[_n - 1];

    for (int u = 0; u < _n; u++)
    {
        for (size_t k = 0; k < grafo[u].size(); k++)
        {
            int v = grafo[u][k].first;
            long long w = grafo[u][k].second;
            int numRua = Ruas[u][k];

            if (!ruaRepetida[numRua] &&
                (distancia0[u] + w + distancian[v] == distMin ||
                 distancia0[v] + w + distancian[u] == distMin))
            {
                RuasSalvas.push_back(numRua);
                ruaRepetida[numRua] = true;
            }
        }
    }

    if (RuasSalvas.size() > 1)
    {
        QuickSort(RuasSalvas, 0, RuasSalvas.size() - 1);
    }

    for (size_t i = 0; i < RuasSalvas.size(); i++)
    {
        std::cout << RuasSalvas[i] << " ";
    }
}

// , cria subgrafo com caminhos mínimos e usa Tarjan para achar pontes do subgrafo encontrando ruas criticas.
void Grafo::ruascristicas()
{
    if (RuasSalvas.empty())
    {
        std::cout << "Parte 3: -1\n";
        return;
    }

    std::vector<std::vector<std::pair<int, int>>> subG(_n);
    std::vector<bool> ruasNoSubgrafo(_m + 1, false);
    for (int numRua : RuasSalvas)
    {
        ruasNoSubgrafo[numRua] = true;
    }

    for (int u = 0; u < _n; u++)
    {
        for (size_t k = 0; k < grafo[u].size(); k++)
        {
            int v = grafo[u][k].first;
            int numRua = Ruas[u][k];
            if (ruasNoSubgrafo[numRua])
            {
                subG[u].push_back({v, numRua});
            }
        }
    }

    std::vector<int> timein(_n, -1), low(_n, -1);
    std::vector<bool> visitado(_n, false);
    int timer = 0;

    for (int i = 0; i < _n; i++)
        if (!visitado[i])
        {
            DFS_Tarjan(i, -1, subG, timein, low, visitado, ruasCriticas, timer);
        }

    if (ruasCriticas.empty())
    {
        std::cout << "-1\n";
        return;
    }

    QuickSort(ruasCriticas, 0, ruasCriticas.size() - 1);

    for (int r : ruasCriticas)
    {
        std::cout << r << " ";
    }
    std::cout << "\n";
}

// DFS de Tarjan para encontrar pontes no subgrafo, adiciona ruas críticas ao vetor.
void Grafo::DFS_Tarjan(int u, int p, std::vector<std::vector<std::pair<int, int>>> &subG,
                       std::vector<int> &timein, std::vector<int> &low,
                       std::vector<bool> &visitado, std::vector<int> &ruasCriticas, int &timer)
{
    visitado[u] = true;
    timein[u] = low[u] = timer++;

    for (auto &[v, numRua] : subG[u])
    {
        if (v == p)
            continue;
        if (visitado[v])
        {
            if(low[u] > timein[v]){
                low[u] = timein[v];
            }
        }
        else
        {
            DFS_Tarjan(v, u, subG, timein, low, visitado, ruasCriticas, timer);
            if (low[u] > low[v])
            {
                low[u] = low[v];
            }

            if (low[v] > timein[u])
            {
                ruasCriticas.push_back(numRua);
            }
        }
    }
}

// algoritmo de ordenação (quicksort sort) para ordenar os Caminhos minimos e as ruas criticas
void Grafo::QuickSort(std::vector<int> &vetor, size_t inicio, size_t fim)
{
    if (inicio >= fim)
    {
        return;
    }
    size_t p = Particiona(vetor, inicio, fim);

    if (p > 0)
    {
        QuickSort(vetor, inicio, p);
    }
    QuickSort(vetor, p + 1, fim);
}

// Particionamento usando mediana de três
size_t Grafo::Particiona(std::vector<int> &vetor, size_t inicio, size_t fim)
{
    int pivo = MedianaDeTres(vetor, inicio, fim);

    size_t i = inicio;
    size_t j = fim;

    while (true)
    {
        while (vetor[i] < pivo)
            i++;

        while (vetor[j] > pivo)
        {
            if (j == 0)
            {
                break;
            }
            j--;
        }

        if (i >= j)
        {
            return j;
        }

        std::swap(vetor[i], vetor[j]);
        i++;
        if (j > 0)
        {
            j--;
        }
    }
}

// Mediana de três para escolher pivô
int Grafo::MedianaDeTres(std::vector<int> &vetor, size_t inicio, size_t fim)
{
    size_t meio = inicio + (fim - inicio) / 2;

    if (vetor[inicio] > vetor[meio])
    {
        std::swap(vetor[inicio], vetor[meio]);
    }

    if (vetor[inicio] > vetor[fim])
    {
        std::swap(vetor[inicio], vetor[fim]);
    }
    if (vetor[meio] > vetor[fim])
    {
        std::swap(vetor[meio], vetor[fim]);
    }
    return vetor[meio];
}

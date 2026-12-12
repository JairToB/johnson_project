
#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <functional>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>

// Valor que representa infinito
const long long INF = std::numeric_limits<long long>::max() / 4;

// =====================================================
// 1. REPRESENTACION DEL GRAFO
// =====================================================

struct Edge {
    int from;
    int to;
    long long weight;
};

class Graph {
public:
    int V;
    std::vector<Edge> edges;

    Graph(int V) {
        this->V = V;
    }

    void addEdge(int u, int v, long long w) {
        edges.push_back({u, v, w});
    }
};

// =====================================================
// 2. BELLMAN-FORD
// =====================================================

bool bellmanFord(const Graph& graph,
                 std::vector<long long>& h) {

    int V = graph.V;

    // Simular el vertice auxiliar de Johnson
    h.assign(V, 0);

    // Relajar las aristas V-1 veces
    for (int i = 0; i < V - 1; i++) {

        bool updated = false;

        for (const Edge& e : graph.edges) {

            if (h[e.to] > h[e.from] + e.weight) {

                h[e.to] = h[e.from] + e.weight;

                updated = true;
            }
        }

        if (!updated) {
            break;
        }
    }

    // Detectar ciclos negativos
    for (const Edge& e : graph.edges) {

        if (h[e.to] > h[e.from] + e.weight) {
            return false;
        }
    }

    return true;
}

// =====================================================
// 3. REPONDERACION DE LAS ARISTAS
// =====================================================

Graph reweightGraph(const Graph& graph,
                    const std::vector<long long>& h) {

    Graph newGraph(graph.V);

    for (const Edge& e : graph.edges) {

        long long newWeight =
            e.weight + h[e.from] - h[e.to];

        newGraph.addEdge(e.from, e.to, newWeight);
    }

    return newGraph;
}

// =====================================================
// 4. LISTA DE ADYACENCIA
// =====================================================

typedef std::vector<
    std::vector<std::pair<int, long long>>
> AdjacencyList;

AdjacencyList buildAdjacencyList(const Graph& graph) {

    AdjacencyList adj(graph.V);

    for (const Edge& e : graph.edges) {

        adj[e.from].push_back({e.to, e.weight});
    }

    return adj;
}

// =====================================================
// 5. DIJKSTRA
// =====================================================

std::vector<long long> dijkstra(
    const AdjacencyList& adj,
    int source
) {

    int V = adj.size();

    std::vector<long long> dist(V, INF);

    // Cola de prioridad: {distancia, vertice}
    std::priority_queue<
        std::pair<long long, int>,
        std::vector<std::pair<long long, int>>,
        std::greater<std::pair<long long, int>>
    > pq;

    dist[source] = 0;

    pq.push({0, source});

    while (!pq.empty()) {

        long long currentDist = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        // Ignorar valores desactualizados
        if (currentDist != dist[u]) {
            continue;
        }

        // Recorrer vecinos
        for (const auto& neighbor : adj[u]) {

            int v = neighbor.first;
            long long weight = neighbor.second;

            long long newDist = dist[u] + weight;

            if (newDist < dist[v]) {

                dist[v] = newDist;

                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

// =====================================================
// 6. JOHNSON COMPLETO
// =====================================================

bool johnson(
    const Graph& graph,
    std::vector<std::vector<long long>>& allDist,
    std::vector<long long>& h
) {

    int V = graph.V;

    // Primera etapa: Bellman-Ford
    if (!bellmanFord(graph, h)) {
        return false;
    }

    // Segunda etapa: Reponderacion
    Graph reweighted = reweightGraph(graph, h);

    // Tercera etapa: construir lista de adyacencia
    AdjacencyList adj = buildAdjacencyList(reweighted);

    // Inicializar matriz de resultados
    allDist.assign(V, std::vector<long long>(V, INF));

    // Ejecutar Dijkstra desde cada vertice
    for (int source = 0; source < V; source++) {

        std::vector<long long> dPrime =
            dijkstra(adj, source);

        // Recuperar distancias originales
        for (int v = 0; v < V; v++) {

            if (dPrime[v] != INF) {

                allDist[source][v] =
                    dPrime[v] - h[source] + h[v];
            }
        }
    }

    return true;
}

// =====================================================
// 7. FLOYD-WARSHALL
// =====================================================

bool floydWarshall(
    const Graph& graph,
    std::vector<std::vector<long long>>& dist
) {

    int V = graph.V;

    // Inicializar matriz de distancias
    dist.assign(V, std::vector<long long>(V, INF));

    // Distancia de cada vertice hacia si mismo
    for (int i = 0; i < V; i++) {
        dist[i][i] = 0;
    }

    // Incorporar las aristas del grafo
    for (const Edge& e : graph.edges) {

        if (e.weight < dist[e.from][e.to]) {
            dist[e.from][e.to] = e.weight;
        }
    }

    // Algoritmo Floyd-Warshall
    for (int k = 0; k < V; k++) {

        for (int i = 0; i < V; i++) {

            if (dist[i][k] == INF) {
                continue;
            }

            for (int j = 0; j < V; j++) {

                if (dist[k][j] == INF) {
                    continue;
                }

                long long newDist =
                    dist[i][k] + dist[k][j];

                if (newDist < dist[i][j]) {
                    dist[i][j] = newDist;
                }
            }
        }
    }

    // Detectar ciclos negativos
    for (int i = 0; i < V; i++) {

        if (dist[i][i] < 0) {
            return false;
        }
    }

    return true;
}

// =====================================================
// 8. MOSTRAR MATRIZ DE DISTANCIAS
// =====================================================

void printMatrix(
    const std::vector<std::vector<long long>>& dist
) {

    for (int i = 0; i < dist.size(); i++) {

        for (int j = 0; j < dist[i].size(); j++) {

            if (dist[i][j] == INF) {
                std::cout << std::setw(8) << "INF";
            }
            else {
                std::cout << std::setw(8) << dist[i][j];
            }
        }

        std::cout << '\n';
    }
}

// =====================================================
// 9. COMPARAR MATRICES
// =====================================================

bool sameDistances(
    const std::vector<std::vector<long long>>& A,
    const std::vector<std::vector<long long>>& B
) {

    if (A.size() != B.size()) {
        return false;
    }

    for (int i = 0; i < A.size(); i++) {

        for (int j = 0; j < A[i].size(); j++) {

            if (A[i][j] != B[i][j]) {
                return false;
            }
        }
    }

    return true;
}

// =====================================================
// 10. GENERACION DE GRAFOS PARA EXPERIMENTOS
// =====================================================

Graph generateGraph(
    int V,
    double density,
    std::mt19937& rng
) {

    Graph graph(V);

    // Potenciales aleatorios
    std::vector<int> potential(V);

    std::uniform_int_distribution<int> potentialDist(-20, 20);

    for (int i = 0; i < V; i++) {
        potential[i] = potentialDist(rng);
    }

    // Crear todos los pares dirigidos posibles
    std::vector<std::pair<int, int>> possibleEdges;

    for (int u = 0; u < V; u++) {

        for (int v = 0; v < V; v++) {

            if (u != v) {
                possibleEdges.push_back({u, v});
            }
        }
    }

    // Mezclar los pares
    std::shuffle(
        possibleEdges.begin(),
        possibleEdges.end(),
        rng
    );

    // Determinar cantidad de aristas
    std::size_t edgeCount =
        static_cast<std::size_t>(
            density * possibleEdges.size()
        );

    std::uniform_int_distribution<int> weightDist(1, 20);

    // Generar aristas con pesos
    for (std::size_t i = 0; i < edgeCount; i++) {

        int u = possibleEdges[i].first;
        int v = possibleEdges[i].second;

        long long baseWeight = weightDist(rng);

        // Construccion que garantiza ausencia de ciclos negativos
        long long weight =
            baseWeight - potential[u] + potential[v];

        graph.addEdge(u, v, weight);
    }

    return graph;
}

// =====================================================
// 11. MEDIR TIEMPO DE JOHNSON
// =====================================================

double measureJohnson(
    const Graph& graph,
    int repetitions
) {

    auto start = std::chrono::steady_clock::now();

    long long checksum = 0;

    for (int i = 0; i < repetitions; i++) {

        std::vector<std::vector<long long>> dist;
        std::vector<long long> h;

        if (!johnson(graph, dist, h)) {
            return -1.0;
        }

        // Utilizar el resultado para evitar descartarlo
        checksum += dist[0][0];
    }

    auto end = std::chrono::steady_clock::now();

    (void)checksum;

    std::chrono::duration<double, std::milli> elapsed =
        end - start;

    return elapsed.count() / repetitions;
}

// =====================================================
// 12. MEDIR TIEMPO DE FLOYD-WARSHALL
// =====================================================

double measureFloydWarshall(
    const Graph& graph,
    int repetitions
) {

    auto start = std::chrono::steady_clock::now();

    long long checksum = 0;

    for (int i = 0; i < repetitions; i++) {

        std::vector<std::vector<long long>> dist;

        if (!floydWarshall(graph, dist)) {
            return -1.0;
        }

        checksum += dist[0][0];
    }

    auto end = std::chrono::steady_clock::now();

    (void)checksum;

    std::chrono::duration<double, std::milli> elapsed =
        end - start;

    return elapsed.count() / repetitions;
}

// =====================================================
// 13. EXPERIMENTOS Y ARCHIVOS CSV
// =====================================================

bool benchmarkSet(
    const std::vector<int>& sizes,
    bool dense,
    std::mt19937& rng
) {

    std::string filename;

    if (dense) {
        filename = "results_dense.csv";
    }
    else {
        filename = "results_sparse.csv";
    }

    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "No se pudo crear " << filename << '\n';
        return false;
    }

    file << "V,E,Johnson_ms,Floyd_ms\n";

    const int repetitions = 3;

    for (int V : sizes) {

        // Densidad promedio 4 aristas salientes por vertice
        double density;

        if (dense) {
            density = 0.35;
        }
        else {
            density = 4.0 / (V - 1);
        }

        // Generar grafo
        Graph graph = generateGraph(V, density, rng);

        // Verificar que ambos algoritmos producen
        // las mismas distancias
        std::vector<std::vector<long long>> distJ;
        std::vector<std::vector<long long>> distF;
        std::vector<long long> h;

        bool validJ = johnson(graph, distJ, h);
        bool validF = floydWarshall(graph, distF);

        if (!validJ || !validF ||
            !sameDistances(distJ, distF)) {

            std::cerr << "Error en la validacion de V = "
                      << V << '\n';

            return false;
        }

        // Medir tiempos
        double timeJ = measureJohnson(graph, repetitions);

        double timeF = measureFloydWarshall(
            graph,
            repetitions
        );

        // Guardar resultados
        file << V << ','
             << graph.edges.size() << ','
             << std::fixed << std::setprecision(6)
             << timeJ << ','
             << timeF << '\n';

        std::cout << "V = " << V
                  << " | E = " << graph.edges.size()
                  << " | Johnson = " << timeJ << " ms"
                  << " | Floyd = " << timeF << " ms\n";
    }

    file.close();

    return true;
}

// =====================================================
// 14. EJECUTAR EXPERIMENTOS
// =====================================================

void runBenchmarks() {

    std::vector<int> sizes = {
        80, 120, 160, 200, 240, 280
    };

    std::mt19937 rng(20261211);

    std::cout << "\n================================\n";
    std::cout << "GRAFOS DISPERSOS\n";
    std::cout << "================================\n";

    if (!benchmarkSet(sizes, false, rng)) {
        return;
    }

    std::cout << "\n================================\n";
    std::cout << "GRAFOS DENSOS\n";
    std::cout << "================================\n";

    if (!benchmarkSet(sizes, true, rng)) {
        return;
    }

    std::cout << "\nArchivos CSV generados correctamente.\n";
}

// =====================================================
// 15. MAIN
// =====================================================

int main() {

    // ---------------------------------------------
    // PRUEBA 1: GRAFO SIN CICLOS NEGATIVOS
    // ---------------------------------------------

    Graph graph(4);

    graph.addEdge(0, 1, 3);
    graph.addEdge(0, 2, 8);
    graph.addEdge(1, 2, -2);
    graph.addEdge(1, 3, 1);
    graph.addEdge(2, 3, 2);

    std::vector<std::vector<long long>> distJ;
    std::vector<long long> h;

    std::cout << "========== JOHNSON ==========\n";

    if (johnson(graph, distJ, h)) {

        std::cout << "\nPotenciales:\n";

        for (int i = 0; i < graph.V; i++) {
            std::cout << "h(" << i << ") = "
                      << h[i] << '\n';
        }

        std::cout << "\nMatriz de distancias Johnson:\n";

        printMatrix(distJ);
    }
    else {

        std::cout << "Existe un ciclo negativo.\n";
    }

    // ---------------------------------------------
    // PRUEBA 2: FLOYD-WARSHALL
    // ---------------------------------------------

    std::vector<std::vector<long long>> distF;

    std::cout << "\n======= FLOYD-WARSHALL =======\n";

    if (floydWarshall(graph, distF)) {

        std::cout << "\nMatriz de distancias Floyd-Warshall:\n";

        printMatrix(distF);
    }
    else {

        std::cout << "Existe un ciclo negativo.\n";
    }

    // ---------------------------------------------
    // COMPARAR RESULTADOS
    // ---------------------------------------------

    std::cout << "\n========== VALIDACION ==========\n";

    if (sameDistances(distJ, distF)) {
        std::cout << "Ambos algoritmos producen los mismos resultados.\n";
    }
    else {
        std::cout << "Los resultados no coinciden.\n";
    }

    // ---------------------------------------------
    // PRUEBA 3: CICLO NEGATIVO
    // ---------------------------------------------

    std::cout << "\n====== PRUEBA CICLO NEGATIVO ======\n";

    Graph negativeGraph = graph;

    negativeGraph.addEdge(3, 1, -4);

    std::vector<std::vector<long long>> negativeDist;
    std::vector<long long> negativeH;

    bool johnsonValid = johnson(
        negativeGraph,
        negativeDist,
        negativeH
    );

    bool floydValid = floydWarshall(
        negativeGraph,
        negativeDist
    );

    if (!johnsonValid) {
        std::cout << "Johnson: ciclo negativo detectado.\n";
    }

    if (!floydValid) {
        std::cout << "Floyd-Warshall: ciclo negativo detectado.\n";
    }

    // ---------------------------------------------
    // PRUEBA 4: EXPERIMENTOS
    // ---------------------------------------------

    std::cout << "\n========== EXPERIMENTOS ==========\n";

    runBenchmarks();

    return 0;
}


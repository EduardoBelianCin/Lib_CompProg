#include <bits/stdc++.h>
using namespace std;

/*
 * Fluxo maximo de custo minimo (ou maximo) com potenciais e Dijkstra.
 * max_flow(s, t) retorna {fluxo_maximo, menor_custo}; use true no terceiro
 * argumento para obter o maior custo entre os fluxos maximos.
 * Tempo: O(VE) para potenciais iniciais se houver custos negativos apos
 * eventual inversao, mais O(F E log E), com F unidades de fluxo enviado.
 * Memoria: O(V + E). Vertices sao indexados de 0 a n-1.
 * Capacidades devem ser nao negativas. Nao aceita ciclos de custo negativo
 * (positivo ao maximizar). Cap, Cost e todos os calculos intermediarios
 * devem caber nos respectivos tipos; |custo| e distancias usadas pelo
 * Dijkstra devem ser menores que INF.
 * Crie um novo objeto para cada execucao de max_flow.
 */

using Cap = long long;
using Cost = long long;

struct MinCostMaxFlow {
    struct Edge {
        int from, to, rev;
        Cap cap, flow;
        Cost cost;
    };

    static constexpr Cost INF = numeric_limits<Cost>::max() / 4;
    int n;
    vector<vector<Edge>> adj;
    vector<Cost> dist, potential;
    vector<Edge*> parent;
    bool computed = false;

    MinCostMaxFlow(int n) : n(n), adj(n), dist(n), potential(n), parent(n) {}

    void add_edge(int u, int v, Cap cap, Cost cost) {
        assert(!computed && 0 <= u && u < n && 0 <= v && v < n);
        assert(cap >= 0 && -INF < cost && cost < INF);
        if (u == v) return; // Lacos nao alteram o fluxo s-t neste modelo.
        adj[u].push_back({u, v, (int)adj[v].size(), cap, 0, cost});
        adj[v].push_back({v, u, (int)adj[u].size() - 1, 0, 0, -cost});
    }

    void initial_potentials(int s) {
        vector<Cost> d(n, INF);
        d[s] = 0;
        for (int it = 0; it < n; it++) {
            bool changed = false;
            for (int u = 0; u < n; u++) if (d[u] != INF) {
                for (const Edge& e : adj[u]) if (e.cap - e.flow > 0) {
                    if (d[u] + e.cost < d[e.to]) {
                        d[e.to] = d[u] + e.cost;
                        changed = true;
                    }
                }
            }
            assert(it != n - 1 || !changed); // Ciclo negativo alcancavel.
            if (!changed) break;
        }
        for (int v = 0; v < n; v++)
            if (d[v] != INF) potential[v] = d[v];
    }

    bool shortest_path(int s, int t) {
        fill(dist.begin(), dist.end(), INF);
        fill(parent.begin(), parent.end(), nullptr);
        vector<bool> settled(n, false);
        using State = pair<Cost, int>;
        priority_queue<State, vector<State>, greater<State>> pq;
        dist[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [du, u] = pq.top(); pq.pop();

            if (du != dist[u] || settled[u]) continue;
            settled[u] = true;

            for (Edge &e : adj[u]) {
                if (e.cap - e.flow <= 0 || settled[e.to]) continue;
                Cost reduced_cost = potential[u] - potential[e.to] + e.cost;
                Cost nd = du + reduced_cost;
                if (nd < dist[e.to]) {
                    dist[e.to] = nd;
                    parent[e.to] = &e;
                    pq.push({nd, e.to});
                }
            }
        }
        if (dist[t] == INF) return false;
        for (int v = 0; v < n; v++)
            if (dist[v] != INF)
                potential[v] += dist[v];
        return true;
    }

    // Retorna: fluxo maximo, custo max/min
    pair<Cap, Cost> max_flow(int s, int t, bool maximize = false) {
        assert(!computed && 0 <= s && s < n && 0 <= t && t < n);
        computed = true;
        if (s == t) return {0, 0};

        if (maximize)
            for (auto &row : adj)
                for (Edge &e : row) e.cost = -e.cost;

        bool neg_cost = false;
        for (const auto &row : adj)
            for (const Edge &e : row)
                if (e.cap > 0 && e.cost < 0) neg_cost = true;
        if (neg_cost) initial_potentials(s);

        Cap total_flow = 0;
        Cost total_cost = 0;
        while (shortest_path(s, t)) {
            Cap pushed = numeric_limits<Cap>::max();
            Cost path_cost = 0;
            for (Edge *e = parent[t]; e; e = parent[e->from]) {
                pushed = min(pushed, e->cap - e->flow);
                path_cost += e->cost;
            }
            for (Edge *e = parent[t]; e; e = parent[e->from]) {
                e->flow += pushed;
                adj[e->to][e->rev].flow -= pushed;
            }
            total_flow += pushed;
            total_cost += pushed * path_cost;
        }

        if (maximize) {
            for (auto &row : adj)
                for (Edge &e : row) e.cost = -e.cost;
            total_cost = -total_cost;
        }
        return {total_flow, total_cost};
    }
};


int main() {
    // Entrada: n m, depois m linhas "u v capacidade custo" (1 a n).
    /* Exemplo:
       3 3
       1 2 2 1
       2 3 2 2
       1 3 1 5
       Saida: 3 11 (fluxo, menor custo).
    */
    int n, m;
    cin >> n >> m;
    MinCostMaxFlow flow(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        Cap cap;
        Cost cost;
        cin >> u >> v >> cap >> cost;
        flow.add_edge(u, v, cap, cost);
    }
    auto [amount, cost] = flow.max_flow(1, n);
    // Para maximizar: flow.max_flow(1, n, true) em um objeto novo.
    cout << amount << ' ' << cost << '\n';
}

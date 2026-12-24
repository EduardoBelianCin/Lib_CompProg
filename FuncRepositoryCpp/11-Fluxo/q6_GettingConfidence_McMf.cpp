#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define printn(v,n) for(int i=0;i<n;i++) cout << v[i] << (i == n-1 ? "\n" : " ")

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


void solve() {
    int n,m; cin >> n;
    m = n;

    vector<vector<ll>> Grid(n, vector<ll>(n));
    vector<vector<double>> G(n, vector<double>(n));
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            cin >> Grid[i][j];
            G[i][j] = log10(Grid[i][j]);
        }
    }


    MinCostMaxFlow M(n+m+2);
    // S = 0 / T = N+M+1
    // Linhas = [1,N]
    // Colunas = [N+1,N+M]
    int S = 0, T = n+m+1;

    // S -> Linhas /e/ Colunas -> T
    // Capacidade = 1, custo = 0
    for(int i=1; i<=n; i++) {
        M.add_edge(S,i, 1, 0);
        M.add_edge(i+n,T, 1, 0);
    }
    // Linhas -> Colunas (se id_l != id_c)
    // Capacidade = 1, custo = G[i][j]
    for(int i=1; i<=n; i++) {
        for(int j=1; j<=n; j++) {
            M.add_edge(i, j+n, 1, G[i-1][j-1]);
        }
    }
    // maximiza o custo
    auto [fluxo, custo_max] = M.max_flow(S,T, true);
    
    // (Opcional) Descobrir qual coluna foi escolhida em cada linha
    vector<int> ans(n);
    for (int i=1; i<=n; i++) {
        for(auto edge : M.adj[i]) {
            if (edge.cap == 1 && edge.flow == 1) {
                int linha = i, coluna = edge.to - n;

                ans[coluna-1] = linha;
            }
        }
    }
    printn(ans, n);
}

int main() {
    ios::sync_with_stdio(false);cin.tie(0);

    solve();
}
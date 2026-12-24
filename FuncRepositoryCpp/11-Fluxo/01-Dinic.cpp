#include <bits/stdc++.h>
using namespace std;

/*
 * Dinic com capacity scaling: fluxo maximo em grafo dirigido.
 * Tempo: O(V E log U), onde U e a maior capacidade; memoria: O(V + E).
 * Capacidades devem ser nao negativas; fluxo total deve caber em Cap.
 * Vertices sao indexados de 0 a n-1.
 * add_edge(u, v, cap) retorna o id da aresta direta. Depois de max_flow,
 * edges[id ^ 1].cap e o fluxo nessa aresta; min_cut_side(s) marca o lado
 * de s no corte minimo. Para aresta nao dirigida, adicione as duas direcoes.
 */

using Cap = long long;

struct Dinic {
    struct Edge {
        int to;
        Cap cap; // Capacidade residual.
    };

    const Cap INF = numeric_limits<Cap>::max() / 4;
    int n;
    vector<Edge> edges;
    vector<vector<int>> adj;
    vector<int> level, ptr;

    Dinic(int n) : n(n), adj(n), level(n), ptr(n) {}

    int add_edge(int u, int v, Cap cap) {
        assert(0 <= u && u < n && 0 <= v && v < n && cap >= 0);
        int id = edges.size();
        edges.push_back({v, cap});
        edges.push_back({u, 0});
        adj[u].push_back(id);
        adj[v].push_back(id ^ 1);
        return id;
    }

    bool bfs(int s, int t, Cap limit) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int id : adj[u]) {
                const Edge &e = edges[id];
                if (level[e.to] == -1 && e.cap >= limit) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }

    Cap dfs(int u, int t, Cap pushed, Cap limit) {
        if (u == t || pushed == 0) return pushed;
        for (int &i = ptr[u]; i < (int)adj[u].size(); i++) {
            int id = adj[u][i];
            Edge &e = edges[id];

            if (level[e.to] != level[u] + 1 || e.cap < limit) continue;

            Cap sent = dfs(e.to, t, min(pushed, e.cap), limit);
            if (sent == 0) continue;

            e.cap -= sent;
            edges[id ^ 1].cap += sent;
            return sent;
        }
        return 0;
    }

    // Calcula o fluxo máximo de s até t.
    Cap max_flow(int s, int t) {
        assert(0 <= s && s < n && 0 <= t && t < n);
        if (s == t) return 0;

        Cap max_cap = 0, flow = 0;
        for (int id = 0; id < (int)edges.size(); id += 2)
            max_cap = max(max_cap, edges[id].cap);
        if (max_cap == 0) return 0;

        Cap limit = 1;
        while (limit <= max_cap / 2) limit <<= 1;
        for (; limit > 0; limit >>= 1) {
            while (bfs(s, t, limit)) {
                fill(ptr.begin(), ptr.end(), 0);
                while (Cap sent = dfs(s, t, INF, limit)) { flow += sent; }
            }
        }
        return flow;
    }

    // Após max_flow, marca os vértices do lado de s no corte mínimo.
    vector<bool> min_cut_side(int s) const {
        assert(0 <= s && s < n);
        vector<bool> seen(n, false);
        queue<int> q;
        seen[s] = true;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int id : adj[u]) {
                const Edge &e = edges[id];
                if (e.cap > 0 && !seen[e.to]) {
                    seen[e.to] = true;
                    q.push(e.to);
                }
            }
        }
        return seen;
    } // side[u] != side[v] se a aresta u->v seria removida no min cut
};


int main() {
    // Entrada: n m, depois m linhas "u v capacidade" (vertices de 1 a n).
    /* Exemplo:
       4 5
       1 2 3
       1 3 2
       2 3 1
       2 4 2
       3 4 3
       Saida: 5
    */
    int n, m;
    cin >> n >> m;
    Dinic flow(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        Cap cap;
        cin >> u >> v >> cap;
        flow.add_edge(u, v, cap);
    }
    cout << flow.max_flow(1, n) << '\n';
}

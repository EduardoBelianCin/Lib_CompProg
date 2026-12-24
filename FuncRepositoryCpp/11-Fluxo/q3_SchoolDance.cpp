#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define a3 array<int,3>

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
};


void solve() {
    int n,m,k; cin >> n >> m >> k;

    // vertices artificiais S=0 e T=1001
    // garotos [1,500] / garotas [501,1000]
    Dinic D(1002);
    int S = 0, T = 1001;

    // S -> Boy
    for(int i=1;i<=n;i++) { D.add_edge(S,i, 1); }
    // Girl -> T
    for(int i=1;i<=m;i++) { D.add_edge(i+500,T, 1); }

    vector<a3> Pares(k);
    for(int i=0; i<k; i++) {
        int a,b; cin >> a >> b;

        int boy = a, girl = b+500;
        // Boy -> Girl
        int id = D.add_edge(boy,girl, 1);

        Pares[i] = {a,b, id};
    }

    ll ans = D.max_flow(S,T);
    cout << ans << "\n";
    for(int i=0; i<k; i++) {
        auto [a,b, id] = Pares[i];

        // se a Aresta a->b é usada no emparelhamento final
        // cap == 0
        if(D.edges[id].cap == 0) { cout << a << " " << b << "\n"; }
    }
}

int main() {
    ios::sync_with_stdio(false);cin.tie(0);

    solve();
}
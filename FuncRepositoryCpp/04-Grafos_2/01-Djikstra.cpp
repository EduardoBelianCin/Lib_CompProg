#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pli pair<ll,int>

vector<ll> djikstra(vector<vector<pli>> &adj, int &sz, int ini=1) {
    vector<ll> dist(sz+1, LLONG_MAX);
    priority_queue<pli, vector<pli>, greater<pli>> pq;

    // custo e inicial
    pq.push({0, ini});
    dist[ini] = 0;

    while(!pq.empty()) {
        auto [d,u] = pq.top(); pq.pop();

        if(d > dist[u]) { continue; }

        for(auto [peso,v] : adj[u]) {
            if(dist[v] > dist[u] + peso) {
                dist[v] = dist[u] + peso;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}



int main() {
    int n = 1e5 + 10;
    vector<ll> dist(n+1, LLONG_MAX);
    vector<vector<pair<int,ll>>> adj(n+1);
    priority_queue<pli, vector<pli>, greater<pli>> pq;

    // custo e inicial
    pq.push({0,1});
    dist[1] = 0;

    while(!pq.empty()) {
        auto [d,u] = pq.top(); pq.pop();

        if(d > dist[u]) { continue; }

        for(auto [v,w] : adj[u]) {
            if(dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
}

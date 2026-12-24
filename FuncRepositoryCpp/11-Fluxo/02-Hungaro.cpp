#include <bits/stdc++.h>
using namespace std;

/*
 * Algoritmo Hungaro: emparelhamento bipartido de custo minimo ou maximo.
 * Recebe matriz retangular completa cost[n][m] e escolhe min(n, m) pares.
 * Tempo: O(min(n,m)^2 * max(n,m)); memoria: O(n*m) pela copia/transposicao.
 * Retorna {valor_otimo, match}; match[i] e a coluna da linha i, ou -1
 * quando n > m e a linha i nao foi escolhida. Indices comecam em 0.
 * Todos os custos, potenciais, custos reduzidos e o resultado devem caber
 * em Cost; custos reduzidos relevantes devem ser menores que INF.
 * Para maximizar, cada custo tambem deve poder ser negado.
 * A matriz deve ser completa: nao use um numero sentinela para proibir pares.
 */

using Cost = long long;

pair<Cost, vector<int>> hungarian(vector<vector<Cost>> cost, bool maximize = false) {
    int original_n = cost.size();
    int n = original_n;
    int m = n ? cost[0].size() : 0;
    for (const auto &row : cost) assert((int)row.size() == m);
    if (n == 0 || m == 0) return {0, vector<int>(n, -1)};

    if (maximize)
        for (auto &row : cost)
            for (Cost &x : row) x = -x;

    bool transposed = n > m;
    if (transposed) {
        vector<vector<Cost>> t(m, vector<Cost>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) t[j][i] = cost[i][j];
        cost.swap(t);
        swap(n, m);
    }

    const Cost INF = numeric_limits<Cost>::max() / 4;
    vector<Cost> u(n + 1), v(m + 1);
    vector<int> p(m + 1), way(m + 1);

    for (int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        vector<Cost> minv(m + 1, INF);
        vector<bool> used(m + 1, false);
        do {
            used[j0] = true;
            int i0 = p[j0], j1 = 0;
            Cost delta = INF;
            for (int j = 1; j <= m; j++) {
                if (!used[j]) {
                    Cost cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }
            assert(j1 != 0); // Exige custos reduzidos menores que INF.
            for (int j = 0; j <= m; j++) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    Cost optimum = maximize ? v[0] : -v[0];
    vector<int> match(original_n, -1);
    if (!transposed) {
        for (int j = 1; j <= m; j++)
            if (p[j] != 0) match[p[j] - 1] = j - 1;
    } else {
        for (int j = 1; j <= m; j++)
            if (p[j] != 0) match[j - 1] = p[j] - 1;
    }
    return {optimum, match};
}


int main() {
    // Entrada: n m, depois n linhas com m custos cada (matriz completa).
    /* Exemplo:
       2 3
       4 1 3
       2 0 5
       Saida:
       3
       0 1
       1 0
       Cada linha da saida apos o custo e "linha coluna".
    */
    int n, m;
    cin >> n >> m;
    vector<vector<Cost>> cost(n, vector<Cost>(m));
    for (auto& row : cost)
        for (Cost& x : row) cin >> x;

    auto [optimum, match] = hungarian(cost); // Use hungarian(cost, true) para maximizar.
    cout << optimum << '\n';
    for (int i = 0; i < n; i++)
        cout << i << ' ' << match[i] << '\n'; // -1 indica linha sem par.
}

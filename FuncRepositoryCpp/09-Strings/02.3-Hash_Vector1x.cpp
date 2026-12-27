#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll MOD = 1000015553;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
static ll base = uniform_int_distribution<int>(356, MOD - 1)(rng);

const int MAXN = 1e6 + 7;
ll expb[MAXN];

void precalc() {
    expb[0] = 1;
    for(int i = 1; i < MAXN; i++) {
        expb[i] = (expb[i - 1] * base) % MOD;
    }
}

// hash do indice i
ll gethash(int i, const vector<int> &A) {
    return (A[i] * expb[i]) % MOD;
}

void solve() {
    int n = 7;
    vector<int> A = {6,7,1,4,2,3,5};

    ll hash = 0;
    for(int i=0;i<n;i++) {
        hash = (hash + gethash(i, A)) % MOD;
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(0);

    precalc();

    solve();
}
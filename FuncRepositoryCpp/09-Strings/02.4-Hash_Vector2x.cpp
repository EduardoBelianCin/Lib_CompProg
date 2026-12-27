#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll MOD1 = 1000015553, MOD2 = 1000028537;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
static ll base = uniform_int_distribution<int>(356, MOD1-1)(rng);

const int MAXN = 1e6 + 7;
ll expb1[MAXN], expb2[MAXN];

void precalc() {
	expb1[0] = expb2[0] = 1;
	for(int i=1; i<MAXN; i++) {
		expb1[i] = (expb1[i-1]*base) % MOD1;
        expb2[i] = (expb2[i-1]*base) % MOD2;
	}
}

// hashes do Indice i
pair<ll,ll> gethash(int i, vector<int> &A) {
    ll h1 = (A[i] * expb1[i]) % MOD1;
    ll h2 = (A[i] * expb2[i]) % MOD2;
    return {h1,h2};
}

void solve() {
    int n = 7;
    vector<int> A = {6,7,1,4,2,3,5};

    ll hash1 = 0, hash2 = 0;
    for(int i=0;i<n;i++) {
        auto [h1,h2] = gethash(i, A);

        hash1 = (hash1 + h1) % MOD1;
        hash2 = (hash2 + h2) % MOD2;
    }
    ll hash = (hash1 << 32) | hash2;
}

int main() {
    ios::sync_with_stdio(false);cin.tie(0);

    precalc();

    solve();
}
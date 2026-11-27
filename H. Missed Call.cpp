#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef vector<pair<int, LL>> EV;

void build(EV &E, vector<int> &T, vector<LL> &P) {
    sort(E.begin(), E.end());
    T.assign(E.size(), 0);
    P.assign(E.size() + 1, 0);
    for (size_t i = 0; i < E.size(); i++) {
        T[i] = E[i].first;
        P[i + 1] = P[i] + E[i].second;
    }
}

LL Q(const vector<int> &T, const vector<LL> &P, int x) {
    int k = upper_bound(T.begin(), T.end(), x) - T.begin();
    return 1 + P[k];
}

void solve(int N, int M, const vector<int> &par, const vector<int> &ord,
           const vector<int> &nodeOf, const vector<int> &te,
           vector<LL> &dA, vector<LL> &uA) {
    vector<vector<int>> ct(N + 1);
    for (int i = 1; i <= M; i++) ct[nodeOf[te[i - 1]]].push_back(i);

    vector<EV> ev(N + 1);
    vector<vector<int>> Dt(N + 1), Ft(N + 1);
    vector<vector<LL>> Dp(N + 1), Fp(N + 1), val(N + 1);
    dA.assign(M + 1, 0);
    uA.assign(M + 1, 0);

    for (int idx = N - 1; idx >= 0; idx--) {
        int w = ord[idx];
        build(ev[w], Dt[w], Dp[w]);
        if (w == ord[0]) continue;
        LL prev = 0;
        for (int u : ct[w]) {
            LL v = Q(Dt[w], Dp[w], u - 1);
            val[w].push_back(v);
            dA[u] = v - prev;
            ev[par[w]].push_back({u, v - prev});
            prev = v;
        }
    }
    for (int idx = 0; idx < N; idx++) {
        int w = ord[idx];
        if (idx == 0) {
            Ft[w] = Dt[w];
            Fp[w] = Dp[w];
            continue;
        }
        int p = par[w];
        EV E = ev[w];
        LL prev = 0;
        for (size_t j = 0; j < ct[w].size(); j++) {
            int u = ct[w][j];
            LL up = Q(Ft[p], Fp[p], u - 1) - (j ? val[w][j - 1] : 0);
            uA[u] = up - prev;
            E.push_back({u, up - prev});
            prev = up;
        }
        build(E, Ft[w], Fp[w]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<pair<int, int>> ft(N - 1);
        vector<vector<pair<int, int>>> adj(N + 1);
        for (int i = 0; i < N - 1; i++) {
            cin >> ft[i].first >> ft[i].second;
            adj[ft[i].first].push_back({ft[i].second, i + 1});
            adj[ft[i].second].push_back({ft[i].first, i + 1});
        }
        vector<int> te(M);
        for (auto &x : te) cin >> x;

        vector<int> par(N + 1, 0), ord, nodeOf(N + 1, 0);
        ord.push_back(1);
        for (size_t i = 0; i < ord.size(); i++) {
            int u = ord[i];
            for (auto [v, id] : adj[u])
                if (v != par[u]) {
                    par[v] = u;
                    nodeOf[id] = v;
                    ord.push_back(v);
                }
        }

        vector<LL> dF, uF, dR, uR;
        solve(N, M, par, ord, nodeOf, te, dF, uF);
        vector<int> tr(te.rbegin(), te.rend());
        solve(N, M, par, ord, nodeOf, tr, dR, uR);

        for (int i = 1; i <= M; i++) {
            int j = M + 1 - i;
            cout << dF[i] * uR[j] + uF[i] * dR[j] << " \n"[i == M];
        }
    }
}
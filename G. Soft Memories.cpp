#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int M;
        LL K;
        cin >> M >> K;

        vector<LL> A(M), P(M + 1, 0);
        for (auto &X : A) cin >> X;
        sort(A.rbegin(), A.rend());
        for (int i = 0; i < M; i++) P[i + 1] = P[i] + A[i];

        LL BEST = 0;
        for (int j = 1; (1 << j) <= M; j++) {
            LL RES = A[0] * j;
            int POS = 1;
            for (int W = j - 1; W >= 2; W--) {
                int CNT = 1 << (j - W - 1);
                RES += (LL)(W - 1) * (P[POS + CNT] - P[POS]);
                POS += CNT;
            }
            int B = 1 << (j - 1);
            RES -= P[M] - P[M - B];
            RES -= K * ((1LL << j) - 1);
            BEST = max(BEST, RES);
        }
        cout << BEST << "\n";
    }
}
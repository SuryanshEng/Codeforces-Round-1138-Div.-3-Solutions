#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin>>T;
    while(T--){
        int N,K; long long P; cin>>N>>K>>P;
        vector<long long> A(N);
        for(auto &X:A) cin>>X;
        sort(A.begin(),A.end());
        vector<long long> PRE(N+1,0);
        for(int I=0;I<N;I++) PRE[I+1]=PRE[I]+A[I];
        long long BEST=0;
        for(int M=0;(long long)M*K<=N;M++){
            long long VAL=M*P+PRE[N]-PRE[(long long)M*K];
            BEST=max(BEST,VAL);
        }
        cout<<BEST<<'\n';
    }
}
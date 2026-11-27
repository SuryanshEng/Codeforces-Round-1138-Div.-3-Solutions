#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin>>T;
    while(T--){
        int N; cin>>N;
        vector<long long> X(N), Y(N);
        for(auto &V:X) cin>>V;
        for(auto &V:Y) cin>>V;
        long long FS=0, FA=0;
        for(int i=N-1;i>=0;I--){
            long long NS=max(X[i]-Y[i]+FS, FA);
            long long NA=min(Y[i]-X[i]+FA, FS);
            FS=NS; FA=NA;
        }
        cout<<(FS>0?"Sunny":FS<0?"Aubrey":"Draw")<<'\n';
    }
}
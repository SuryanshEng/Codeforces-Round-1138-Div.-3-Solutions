#include <bits/stdc++.h>
using namespace std;
int P[200005];
int FIND(int X){ return P[X]==X?X:P[X]=FIND(P[X]); }
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin>>T;
    while(T--){
        int N,M; cin>>N>>M;
        for(int i=1;i<=N;i++) P[i]=i;
        int TOT=2*M+2*(N+1);
        vector<vector<int>> G(TOT);
        vector<int> IND(TOT,0), OWN(TOT,0);
        auto HUB=[&](int V,int C){ return 2*M+2*V+(C-1); };
        for(int i=0;i<M;i++){
            int U,V,C; cin>>U>>V>>C;
            P[FIND(U)]=FIND(V);
            int D0=2*i, D1=2*i+1;
            G[D0].push_back(HUB(V,C));
            G[D1].push_back(HUB(U,C));
            G[HUB(U,3-C)].push_back(D0);
            G[HUB(V,3-C)].push_back(D1);
            OWN[D0]=U; OWN[D1]=V;
        }
        for(int V=1;V<=N;V++){
            OWN[HUB(V,1)]=V;
            OWN[HUB(V,2)]=V;
        }
        for(int X=0;X<TOT;X++) for(int Y:G[X]) IND[Y]++;
        vector<int> ST;
        vector<char> GONE(TOT,0);
        for(int X=0;X<TOT;X++) if(IND[X]==0) ST.push_back(X);
        while(!ST.empty()){
            int X=ST.back(); ST.pop_back();
            GONE[X]=1;
            for(int Y:G[X]) if(--IND[Y]==0) ST.push_back(Y);
        }
        set<int> COMP;
        for(int X=0;X<TOT;X++)
            if(!GONE[X] && OWN[X]) COMP.insert(FIND(OWN[X]));
        cout<<COMP.size()<<'\n';
    }
}
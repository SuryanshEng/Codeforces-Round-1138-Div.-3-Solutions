#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin>>T;
    while(T--){
        long long u,a,b; cin>>u>>a>>b;
        long long C=b+1;
        auto OK=[&](long long R){
            long long Q=R/C, REM=R%C;
            if(Q>=45) return false;
            __int128 TOT=(__int128)REM*((1LL<<(Q+1))-1)+(__int128)(C-REM)*((1LL<<Q)-1);
            return TOT<(__int128)u+(__int128)R*a;
        };
        long long LO=0, HI=30*C+5;
        while(LO<HI){
            long long MID=(LO+HI+1)/2;
            if(OK(MID)) LO=MID; else HI=MID-1;
        }
        cout<<u+LO*a<<'\n';
    }
}
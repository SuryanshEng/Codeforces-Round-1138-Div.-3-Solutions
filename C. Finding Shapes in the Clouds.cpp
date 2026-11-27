#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin>>T;
    while(T--){
        int N; string S; cin>>N>>S;
        bool ALT=true;
        for(int i=1;i<N;i++) if(S[i]==S[i-1]){ ALT=false; break; }
        cout<<((N%2==0&&!ALT)||(N==0)?"YES":"NO")<<'\n';
    }
}
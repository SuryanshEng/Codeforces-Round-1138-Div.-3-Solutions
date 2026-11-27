#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin>>T;
    while(T--){
        int L,A,B; cin>>L>>A>>B;
        int G1=__gcd(A,L), G2=__gcd(B,L);
        int LC=G1/__gcd(G1,G2)*G2;
        cout<<L/LC<<'\n';
    }
}
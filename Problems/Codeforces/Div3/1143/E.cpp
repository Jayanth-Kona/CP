#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    
    int t ; cin >> t;

    while(t--){
        int n ; cin >> n;

        ll pairs = 0;
        map<array<ll , 4> , ll> map;

        ll a = 0 , sa = 0;
        ll b = 1 , sb = 0;
        map[{a , sa , b , sb}] = 1;

        for(int i = 1 ; i <= n ; i++){
            char op ; cin >> op;

            if(op == 'T'){
                ll x ; cin >> x;
                sa += x;
                sb -= x;
            }
            else{
                swap(a , b);
                swap(sa , sb);
            }

            pairs += map[{a , sa , b , sb}]++;
        }

        cout << pairs << "\n";
    }

    return 0;
}


/*
    6
    S
    S
    T 2
    S
    T 2
    S
    
   Counter   Counter
      A         B
    a + 0     b + 0 (initial)
    b + 0     a + 1 
    a + 0     b + 2
    a + 2     b - 2
    b - 2     a + 2
    b + 0     a + 5
    a + 0     b + 6

*/
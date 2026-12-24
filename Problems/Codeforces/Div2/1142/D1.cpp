#include<bits/stdc++.h>
using namespace std;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        int n ; cin >> n;

        vector<int> jumpower(n);

        for(int i = 0 ; i < n ; i++){
            int xi , hi ; cin >> xi >> hi;
            jumpower[i] = xi + hi;
        }

        map<int , int> rest;
        rest[jumpower[0]] = 0;
        rest[jumpower[0] + 1] = 1;
        
        for(int i = 1 ; i < n ; i++){
            if(rest.count(jumpower[i]) && !rest.count(jumpower[i] + 1)){
                rest[jumpower[i] + 1] = 1 + rest[jumpower[i]];
            }
        }

        int ans = 2e9;

        for(auto &[x , r] : rest){
            if(x >= jumpower[n - 1]){
                ans = min(ans , r);
            }
        }

        cout << (ans == 2e9 ? -1 : ans) << "\n";
    }

    return 0;
}

/* 
        xi       xj
        hi       hj

        hi >= (xj - xi) + hj
        hi + xi >= hj + xj

        xi + hi

        start        End (status = jumps)
        10            10 (yes = 1)
        10            11 (yes = 1)
        10     11     12 (yes = 2)

        9 ->  10  ->  11  ->  12  ->  13  ->  14 (can go sequentially)

        no need to mark < currJumpPower (why? see below)
        if lower jump will lead to destination, and then source of lower jump will also lead (that too with minimum steps)
        9  ->   10      6 ->  7 ->  8  -> 9 -> 9 -> 10 -> 11 -> 12 -> 13 ->  14
 */
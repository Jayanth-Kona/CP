#include<bits/stdc++.h>
using namespace std;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        int a , d , l , r , k;
        cin >> a >> d >> l >> r >> k;

        while(true){
            if(l <= a && a <= r){
                a = r + 1;
            }
            else{
                if(--k == 0){
                    cout << a << "\n";
                    break;
                }
                a += d;
            }
        }
    }

    return 0;
}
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

        vector<int> a(n + 2 , 2e9);
        for(int i = 1 ; i <= n ; i++) cin >> a[i];

        bool good = true;
        for(int i = 1 ; i < n ; i++){
            if(abs(a[i] - a[i + 1]) > 1){
                good = false;
                break;
            }
        }

        if(!good){
            cout << "-1\n";
            continue;
        }

        int claps = 0;
        for(int i = 1 ; i <= n ; i++){
            if(a[i] <= a[i - 1] && a[i] <= a[i + 1]){
                claps++;
            }
        }

        cout << claps << "\n";
    }

    return 0;
}
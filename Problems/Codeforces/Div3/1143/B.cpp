#include<bits/stdc++.h>
using namespace std;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        int n , m ; cin >> n >> m;

        vector<int> ice(n);
        vector<string> layers(n);
        for(int i = 0 ; i < n ; i++){
            cin >> layers[i];
            ice[i] = count(layers[i].begin() , layers[i].end() , '#');
        }

        vector<int> order(n);
        iota(order.begin() , order.end() , 0);
        sort(order.begin() , order.end() , [&](int i , int j){
            return ice[i] == ice[j] ? layers[i] > layers[j] : ice[i] > ice[j];
        });

        bool good = true;

        for(int i = 1 ; i < n && good ; i++){
            int p = order[i - 1];
            int c = order[i];
            for(int j = 0 ; j < m ; j++){
                if(layers[p][j] == '.' && layers[c][j] == '#'){
                    good = false;
                    break;
                }
            }
        }

        if(good) cout << "YES\n";
        else cout << "NO\n";
    }

    return 0;
}
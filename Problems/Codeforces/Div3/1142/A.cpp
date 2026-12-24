#include<bits/stdc++.h>
using namespace std;

int main(){
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t ; cin >> t;

    while(t--){
        int n ; cin >> n;

        int maxi = 0;
        int first , last;

        for(int i = 1 ; i <= n ; i++){
            int num ; cin >> num;
            maxi = max(maxi , num);
            if(i == 1) first = num;
            if(i == n) last = num;
        }

        if(first == maxi || last == maxi) cout << (maxi - 1) << "\n";
        else cout << max(0 , maxi - 2) << "\n";
    }

    return 0;
}
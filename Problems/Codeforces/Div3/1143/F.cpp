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

        int ans = 0;
        int prevEnd = 0 , minEnd = n + 1;

        for(int i = 1 ; i <= n ; i++){
            int curr ; cin >> curr;

            minEnd = min(minEnd , max(prevEnd + curr , i));

            if(minEnd == i){
                ans++;
                prevEnd = i;
                minEnd = n + 1;
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
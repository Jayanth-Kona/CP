#include<bits/stdc++.h>
using namespace std;
using ll = long long;

const int maxN = 2e5 + 5;

ll a[maxN] , dp[maxN][2];

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        int n ; cin >> n;
        
        for(int i = 0 ; i < n ; i++) cin >> a[i];

        dp[0][0] = 0;
        dp[0][1] = 0;

        for(int i = 1 ; i < n ; i++){
            // a b c d

            ll abcd = abs(a[i] - a[i - 1]) + dp[i - 1][0];
            ll acbd = i >= 2 ? abs(a[i] - a[i - 2]) + dp[i - 1][1] : 1e18;

            ll abdc = abs(a[i] - a[i - 1]) + (i >= 2 ? abs(a[i] - a[i - 2]) + dp[i - 2][0] : 0);
            ll badc = abs(a[i] - a[i - 1]) + (i >= 3 ? abs(a[i] - a[i - 3]) + dp[i - 2][1] : 1e18);

            dp[i][0] = min(abcd , acbd);
            dp[i][1] = min(abdc , badc);
        }

        cout << min(dp[n - 1][0] , dp[n - 1][1]) << "\n";
    }

    return 0;
}
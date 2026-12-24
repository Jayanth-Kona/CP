#include<bits/stdc++.h>
using namespace std;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        int n , k ; cin >> n >> k;
        string s ; cin >> s;

        vector<int> p(n) , prevW(n , -1);
        for(int i = 0 , pw = -1 ; i <  n ; i++){
            p[i] = (s[i] == 'o') + (i > 0 ? p[i - 1] : 0);
            
            if(s[i] == 'w') pw = i;
            prevW[i] = pw;
        }

        int ans = 0;

        for(int i = n - 1 ; i >= 2 ; i--){
            // wl
            int wl = (s[i - 1] != 'w') + (s[i] != 'l');
            if(wl <= k){
                int rem_k = k - wl;
                int curO = p[i - 2];

                if(curO > 0 || rem_k > 0){
                    int maxO = min(i - 1 , curO + rem_k);
                    ans = max(ans , maxO + 1 + 1);
                }
            }


            // w*l
            if(prevW[i - 1] >= 1){
                int wl = 0 + (s[i] != 'l');
                if(wl <= k){
                    int rem_k = k - wl;
                    int curO = p[prevW[i - 1] - 1];

                    if(curO > 0 || rem_k > 0){
                        int maxO = min(prevW[i - 1] , curO + rem_k);
                        ans = max(ans , maxO + 1 + 1);
                    }
                }
            }
        }

        cout << ans << "\n";

    }

    return 0;
}
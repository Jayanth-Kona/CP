#include<bits/stdc++.h>
using namespace std;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        using ll = long long;

        ll n , s ; cin >> n >> s;

        ll base = n * (n + 1) / 2;

        if(s - base >= 0){
            ll x = (s - base) / n;
            ll y = s - base - x * n;

            for(int num = 1 ; num <= n ; num++){
                int curr = num + x;
                if(n - num < y) curr++;
                cout << curr << " ";
            }

            cout << "\n";
        }
        else{
            cout << "-1\n";
        }
    }

    return 0;
}


/*
    let, sum = (1 + x) + (2 + x) + (3 + x) + ... + (n + x)
         sum = (n * (n + 1)) / 2 + n * x

    sum <= s (because we can always increase last element and still all elements are distinct)
     
    let, base = n * (n + 1) / 2

    x <= (s - base) / n 

    if(sum == s){
        diff = n - 1
    }
    else{
        int extra = s - base - x * n

        for sure extra < n,
        because if extra >= n, then there will be 'z' such that (1 + z) + (2 + z) + .. + (n + z) <= s
        but 'x' is the largest we shift, so x = z + 1, doesn't make sense

        Now, we can shift rightmost 'extra' elements by 1
        which will increase diff by just 1
        
        (1 + x) + (2 + x) + .... + (n + x) <= s
        (1 + x) + (2 + x) + .... + (n + x) + (1 + 1 + ... + 'y' times), where y = extra

    }
*/
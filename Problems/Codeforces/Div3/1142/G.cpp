#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("c:/github-repos/CP/input.txt" , "r" , stdin);
        freopen("c:/github-repos/CP/output.txt" , "w" , stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        int n ; cin >> n;

        vector<ll> a(n);
        for(ll &num : a) cin >> num;

        vector<ll> firstDerivate(n - 1);

        vector<ll> secondDerivate(n - 2);
        for(ll &num : secondDerivate) cin >> num;

        bool good = false;
        vector<bool> vis(n + 1);

        for(int d0 = -(n - 1) ; d0 <= +(n - 1) ; d0++){
            if(d0 == 0) continue;

            firstDerivate[0] = d0;
            for(int i = 1 ; i < n - 1 ; i++){
                firstDerivate[i] = secondDerivate[i - 1] + firstDerivate[i - 1];
            }

            a[0] = 0;
            ll minElement = 0;
            for(int i = 1 ; i < n ; i++){
                a[i] = firstDerivate[i - 1] + a[i - 1];
                minElement = min(minElement , a[i]);
            }

            good = true;

            ll shift = 1LL - minElement;
            fill(vis.begin() , vis.end() , false);

            for(ll &num : a){
                num += shift;
                if(1 <= num && num <= n && vis[num] == false){
                    vis[num] = true;
                }
                else{
                    good = false;
                    break;
                }
            }

            if(good == true) break;
        }

        if(good == true){
            for(ll num : a) cout << num << " ";
            cout << "\n";
        }
        else{
            cout << "-1\n";
        }
    }

    return 0;
}

/*
    Quick Idea:
        We are given the 2nd differences (b), and we want to find a permutation 'a' of 1..n.

        1. First thought: Can we fix a[0]?
           - Knowing a[0] and b[0] = a[2] - 2*a[1] + a[0] still leaves TWO unknowns (a[1] and a[2]).
           - Too many choices -> dead end.

        2. Better thought: Fix d[0] (the 1st difference: a[1] - a[0]) instead!
           - Since b[i] = d[i+1] - d[i] is already given, fixing just d[0] uniquely forces
             the ENTIRE 'd' array in O(N): d[i] = d[i-1] + b[i-1].
           - And since a[0], a[1] are distinct values in [1..n], d[0] can only be in
             [-(n-1), +(n-1)] \ {0} -> only O(N) choices to try.

        3. How to build 'a' from 'd' without guessing a[0]?
           - 'd' only tells us the relative gaps between elements of 'a'.
           - Shifting every element of 'a' by the same constant doesn't change 'd' or 'b'.
           - So just assume a[0] = 0 and build the relative sequence: a[i] = a[i-1] + d[i-1].

        4. Shift & Verify:
           - A valid permutation of 1..n MUST have its minimum element equal to 1.
           - Shift the whole array by (1 - minElement) so the minimum lands on 1.
           - Finally, check if every element is in [1..n] and distinct.

        Complexity: O(N) choices for d[0] * O(N) build & check = O(N^2).
*/
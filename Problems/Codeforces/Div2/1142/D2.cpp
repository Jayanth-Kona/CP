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

        vector<int> jumpower(n);

        for(int i = 0 ; i < n ; i++){
            int xi , hi ; cin >> xi >> hi;
            jumpower[i] = xi + hi;
        }

        int start = jumpower[0];
        int end = jumpower[n - 1];

        if(start >= end){
            cout << "0\n";
        }
        else if(start + 1 == end){
            cout << "1\n";
        }
        else{
            // Menger's Theorem
            map<int , int> disjointPaths;
            for(int i = 1 ; i <= n - 2 ; i++){
                int v = jumpower[i];
                if(v == start + 1){
                    disjointPaths[v]++;
                }
                else if(start + 1 < v && v < end && disjointPaths[v - 1] > 0){
                    disjointPaths[v - 1]--;
                    disjointPaths[v]++;
                }
            }

            cout << (disjointPaths[end - 1] > k ? end - start : -1) << "\n";
        }
    }

    return 0;
}

/* 
    The Core Idea:

    By Menger's Theorem, a path survives any "k" removals,
    if and only if there are at least "k+1" vertex-disjoint subsequences of the form:

        start + 1  ->  start + 2  ->  ...  ->  end - 1

    You can count the maximum number of disjoint chains greedily in one left-to-right pass.

    Let "cnt[x]" be the number of active chains currently ending at value "x":

    - When you see (val == start + 1):
        start a new chain cnt[val]++

    - When you see (start + 1 < val < end):
        if there is a chain waiting at "val - 1", (i.e, cnt[val - 1] > 0), extend it ("cnt[val - 1]--", "cnt[val]++").
        Otherwise, ignore it.

    At the end, `cnt[end - 1]` is the exact maximum number of vertex-disjoint paths.

    If `cnt[end - 1] > k`, output `end - start`; otherwise output `-1`.

 */
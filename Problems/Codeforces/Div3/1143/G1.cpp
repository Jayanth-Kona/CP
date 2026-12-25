#include<bits/stdc++.h>
using namespace std;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("c:/github-repos/CP/input.txt" , "r" , stdin);
        freopen("c:/github-repos/CP/output.txt" , "w" , stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        int n ; cin >> n;

        vector<int> a(n + 1);
        for(int i = 1 ; i <= n ; i++) cin >> a[i];

        vector<int> degree(n + 1 , 0);
        vector<vector<int>> Tree(n + 1);

        for(int i = 1 ; i <= n - 1 ; i++){
            int u , v ; cin >> u >> v;
            degree[u]++;
            degree[v]++;
            Tree[u].push_back(v);
            Tree[v].push_back(u);
        }

        queue<int> queue;
        for(int v = 1 ; v <= n ; v++){
            if(degree[v] == 1){
                degree[v]--;
                queue.push(v);
            }
        }

        int deleted = 0;

        while(queue.empty() == false){
            int v = queue.front();
            queue.pop();

            for(int u : Tree[v]){
                if(a[v] < a[u]){
                    if(--degree[u] == 1) queue.push(u);
                    deleted += 1;
                    break;
                }
            }
        }

        cout << (n - deleted) << "\n";
    }

    return 0;
}
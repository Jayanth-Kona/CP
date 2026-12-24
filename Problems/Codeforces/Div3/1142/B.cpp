#include<bits/stdc++.h>
using namespace std;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif

    int t ; cin >> t;

    while(t--){
        string s ; cin >> s;

        if(s.back() == 'L'){
            cout << "-1\n";
        }
        else{
            long long last = 1;

            for(int i = (int)s.size() - 1 ; i >= 0 ; i--){
                if(s[i] == 'S'){
                    last = 2 * last + 1;
                }
                else{
                    last += 1;
                }
            }

            cout << last << "\n";
        }
    }

    return 0;
}

/*
    15 -> 7 + 8 -> 7 S
    7  -> 3 + 4 -> 3 S
    3  -> 2 + 1 -> 1 S

    5 -> 4 + 1 -> 4 L
    4 -> 3 + 1 -> 3 L
    3 -> 2 + 1 -> 1 S
*/
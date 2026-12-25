#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    
    int t ; cin >> t;

    while(t--){
        int n ; cin >> n;

        map<ll , ll> map;
        for(int i = 1 ; i <= n ; i++){
            int num ; cin >> num;
            map[num]++;
        }

        ll moves = 0 , power[32]{0};

        for(auto &[currpos , freq] : map){
            if((currpos & (currpos - 1)) == 0){
                power[__builtin_ctzll(currpos)] += freq;
            }
            else if(freq > 1){
                moves += freq - 1;
                map[currpos + (currpos & -currpos)] += freq - 1;
            }
        }

        ll rem = 0;
        for(int p = 0 ; p <= 31 ; p++){
            moves += rem;
            rem += power[p];
            if(rem > 0) rem -= 1;
        }
        moves += rem * (rem + 1) / 2;

        cout << moves << "\n";
    }

    return 0;
}

/*

    Core Idea:
        - Any number catches the powers of 2 very soon (by given operation: x += x & -x)

    Phase-I:
        - so simulate that process, until number if either power of 2 or has freq of 1
        - In this phase, any number which reaches power of 2, won't exceed 2^31

    Phase-II:
        - Every number is a power of 2
        - make them unique
        - This is similar to given 'n' numbers, make every number unique, by adding +1 any number of times
        - In this phase, obv power crosses 31, but then we can just lineralize by (+1) (+2) (+3) ,,, to left out powers at the end
        
*/
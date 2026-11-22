#include<bits/stdc++.h>
using namespace std;

class FenwickTree{
private:
    int N;
    vector<int> tree;

public:
    FenwickTree(int N){
        this->N = N;
        tree.resize(N + 1 , 0);
    }

    FenwickTree(int N , vector<int> &A){
        this->N = N;
        tree.resize(N + 1 , 0);
        for(int i = 0 ; i < N ; i++) add(i , A[i]);
    }

    void add(int index , int val){
        for(int i = index + 1 ; i <= N ; i += i & -i){
            tree[i] += val;
        }
    }

    int sum(int index){
        int ans = 0;
        for(int i = index + 1 ; i > 0 ; i -= i & -i){
            ans += tree[i];
        }
        return ans;
    }

    int query(int l , int r){
        return sum(r) - (l > 0 ? sum(l - 1) : 0);
    }

    void update(int index , int value){
        add(index , -query(index , index) + value);
    }
};

int main(){
   
    return 0;
}
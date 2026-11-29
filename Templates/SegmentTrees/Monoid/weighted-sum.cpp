#include<bits/stdc++.h>
using namespace std;
using ll = long long;

class Monoid{
public:
    ll sum;
    ll len;
    ll wei;

    Monoid(){
        len = 0;
        sum = wei = 0;
    }

    Monoid(ll num){
        len = 1;
        sum = wei = num;
    }

    friend Monoid operator+(const Monoid &u , const Monoid &v){
        Monoid uv;
        uv.sum = u.sum + v.sum;
        uv.len = u.len + v.len;
        uv.wei = u.wei + v.wei + v.sum * u.len;
        return uv;
    }
};

class SegmentTree{
private:
    int N;
    vector<Monoid> Tree;

public:
    SegmentTree(vector<int> &A){
        N = A.size();
        Tree.resize(N << 2 | 2);
        Build(1 , 0 , N - 1 , A);
    }

    Monoid Build(int node , int low , int high , vector<int> &A){
        if(low == high) return Tree[node] = Monoid(A[low]);
        int mid = (low + high) >> 1;
        return Tree[node] = Build(node << 1 , low , mid , A) + Build(node << 1 | 1 , mid + 1 , high , A);
    }

    Monoid Query(int node , int low , int high , int qL , int qR){
        if(high < qL || low > qR) return Monoid();
        if(qL <= low && high <= qR) return Tree[node];
        int mid = (low + high) >> 1;
        return Query(node << 1 , low , mid , qL , qR) + Query(node << 1 | 1 , mid + 1 , high , qL , qR);
    }

    Monoid Query(int qL , int qR){
        return Query(1 , 0 , N - 1 , qL , qR);
    }

    void Update(int index , int value){
        Update(1 , 0 , N - 1 , index , value);
    }

    Monoid Update(int node , int low , int high , int index , int value){
        if(low == high) return Tree[node] = Monoid(value);
        int mid = (low + high) >> 1;
        if(index <= mid) Update(node << 1, low, mid, index, value);
        else Update(node << 1 | 1, mid + 1, high, index, value);
        return Tree[node] = Tree[node << 1] + Tree[node << 1 | 1];
    }
};

int main(){
    cout << "let's go !!" << endl;
}
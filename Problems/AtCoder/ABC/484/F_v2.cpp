#include<bits/stdc++.h>
using namespace std;

const int INF = 1e9;

class Monoid{
public:
    int minValue;
    int maxValue;

    Monoid(int value = -1){
        minValue = value == -1 ? +INF : value;
        maxValue = value == -1 ? -INF : value;
    }

    friend Monoid operator+(const Monoid &u , const Monoid &v){
        Monoid uv;
        uv.minValue = min(u.minValue , v.minValue);
        uv.maxValue = max(u.maxValue , v.maxValue);
        return uv;
    }
};

class SegmentTree{
private:
    vector<Monoid> Tree;

public:
    SegmentTree(int N , vector<int> &A){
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

    void Update(int node , int low , int high , int index , int value){
        if(low == high){
            Tree[node] = Monoid(value);
            return;
        }
        else{
            int mid = (low + high) >> 1;
            if(index <= mid) Update(node << 1, low, mid, index, value);
            else Update(node << 1 | 1, mid + 1, high, index, value);
            Tree[node] = Tree[node << 1] + Tree[node << 1 | 1];
        }
    }
};

int main(){
    int N , Q ; cin >> N >> Q;

    vector<int> A(N);
    for(int &Ai : A) cin >> Ai;

    SegmentTree seg(N , A);

    for(int i = 0 ; i < Q ; i++){
        int T ; cin >> T;

        if(T == 1){
            int index , value ; cin >> index >> value;
            seg.Update(1 , 0 , N - 1 , index - 1 , value);
        }
        else{
            int qL , qR ; cin >> qL >> qR;
            Monoid LR = seg.Query(1 , 0 , N - 1 , qL - 1 , qR - 1);

            if(LR.minValue == +INF || LR.minValue == LR.maxValue){
                cout << "Yes\n";
            }
            else{
                cout << "No\n";
            }
        }
    }

    return 0;
}
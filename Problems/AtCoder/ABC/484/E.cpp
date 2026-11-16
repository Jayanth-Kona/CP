#include<bits/stdc++.h>
using namespace std;
using ll = long long;

class SegmentTree{
private:
    int N;
    vector<int> Tree;

public:
    SegmentTree(int N){
        this->N = N;
        Tree.resize(N << 2 | 2 , 0);
    }

    int merge(int a , int b){
        return a + b;
    }

    int reject(){
        return 0;
    }

    int sum(int qL , int qR){
        return query(1 , 0 , N - 1 , qL , qR);
    }

    int add(int index , int value){
        return update(1 , 0 , N - 1 , index , value);
    }

    int query(int node , int low , int high , int qL , int qR){
        if(low >  qR || high <  qL) return reject();
        if(low >= qL && high <= qR) return Tree[node];
        int mid = (low + high) >> 1;
        return merge(query(node << 1 , low , mid , qL , qR) , query(node << 1 | 1 , mid + 1 , high , qL , qR));
    }

    int update(int node , int low , int high , int index , int value){
        if(low == high) return Tree[node] += value;
        int mid = (low + high) >> 1;
        if(index <= mid) update(node << 1 , low , mid , index , value);
        else update(node << 1 | 1 , mid + 1 , high , index , value);
        return Tree[node] = merge(Tree[node << 1] , Tree[node << 1 | 1]);
    }
};

int main(){
    ll N , L , R;
    cin >> N >> L >> R;

    vector<ll> A(N);
    for(ll &Ai : A) cin >> Ai;

    vector<ll> sums(N + 1);
    sums[0] = 0;
    for(int i = 1 ; i <= N ; i++) sums[i] = A[i - 1] + sums[i - 1];
    sort(sums.begin() , sums.end());
    sums.erase(unique(sums.begin() , sums.end()) , sums.end());

    auto getID = [&](ll sum) -> int{
        return lower_bound(sums.begin() , sums.end() , sum) - sums.begin();
    };

    int M = sums.size();

    SegmentTree seg(M);
    seg.add(getID(0) , +1);

    auto lessThanOrEquals = [&](ll sum , ll limit) -> ll{
        ll minRemove = sum - limit;
        return seg.sum(getID(minRemove) , M - 1);
    };

    ll psum = 0 , ans = 0;

    for(int i = 0 ; i < N ; i++){
        psum += A[i];
        ans += lessThanOrEquals(psum , R) - lessThanOrEquals(psum , L - 1);
        seg.add(getID(psum) , +1);
    }

    cout << ans;

    return 0;
}
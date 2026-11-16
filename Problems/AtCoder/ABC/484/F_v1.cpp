#include<bits/stdc++.h>
using namespace std;

class maxTree{
private:
    vector<int> Tree;

public:
    maxTree(vector<int> &nums){
        int N = nums.size();
        Tree.resize(N << 2 | 2);
        build(1 , 0 , N - 1 , nums);
    }

    int merge(int a , int b){
        return max(a , b);
    }

    int reject(){
        return -1e9;
    }

    int build(int node , int low , int high , vector<int> &nums){
        if(low == high) return Tree[node] = nums[low];
        int mid = (low + high) >> 1;
        return Tree[node] = merge(build(node << 1 , low , mid , nums) , build(node << 1 | 1 , mid + 1 , high , nums));
    }

    int query(int node , int low , int high , int ql , int qr){
        if(low >  qr || high <  ql) return reject();
        if(low >= ql && high <= qr) return Tree[node];
        int mid = (low + high) >> 1;
        return merge(query(node << 1 , low , mid , ql , qr) , query(node << 1 | 1 , mid + 1 , high , ql , qr));
    }

    int update(int node , int low , int high , int index , int val){
        if(low == high) return Tree[node] = val;
        int mid = (low + high) >> 1;
        if(index <= mid) update(node << 1 , low , mid , index , val);
        else update(node << 1 | 1 , mid + 1 , high , index , val);
        return Tree[node] = merge(Tree[node << 1] , Tree[node << 1 | 1]);
    }
};

class minTree{
private:
    vector<int> Tree;

public:
    minTree(vector<int> &nums){
        int N = nums.size();
        Tree.resize(N << 2 | 2);
        build(1 , 0 , N - 1 , nums);
    }

    int merge(int a , int b){
        return min(a , b);
    }

    int reject(){
        return +1e9;
    }

    int build(int node , int low , int high , vector<int> &nums){
        if(low == high) return Tree[node] = nums[low];
        int mid = (low + high) >> 1;
        return Tree[node] = merge(build(node << 1 , low , mid , nums) , build(node << 1 | 1 , mid + 1 , high , nums));
    }

    int query(int node , int low , int high , int ql , int qr){
        if(low >  qr || high <  ql) return reject();
        if(low >= ql && high <= qr) return Tree[node];
        int mid = (low + high) >> 1;
        return merge(query(node << 1 , low , mid , ql , qr) , query(node << 1 | 1 , mid + 1 , high , ql , qr));
    }

    int update(int node , int low , int high , int index , int val){
        if(low == high) return Tree[node] = val;
        int mid = (low + high) >> 1;
        if(index <= mid) update(node << 1 , low , mid , index , val);
        else update(node << 1 | 1 , mid + 1 , high , index , val);
        return Tree[node] = merge(Tree[node << 1] , Tree[node << 1 | 1]);
    }
};

int main(){
    int n , q ; cin >> n >> q;

    vector<int> mini(n) , maxi(n);

    for(int i = 0 ; i < n ; i++){
        int num ; cin >> num;
        mini[i] = num == -1 ? +1e9 : num;
        maxi[i] = num == -1 ? -1e9 : num;
    }

    minTree mint(mini);
    maxTree maxt(maxi);

    for(int i = 0 ; i < q ; i++){
        int t ; cin >> t;

        if(t == 1){
            int index , num;
            cin >> index >> num;

            index -= 1;

            mint.update(1 , 0 , n - 1 , index , num == -1 ? +1e9 : num);
            maxt.update(1 , 0 , n - 1 , index , num == -1 ? -1e9 : num);
        }
        else{
            int l , r;
            cin >> l >> r;

            l -= 1;
            r -= 1;

            int minLR = mint.query(1 , 0 , n - 1 , l , r);
            int maxLR = maxt.query(1 , 0 , n - 1 , l , r);

            if(minLR == 1e9 || minLR == maxLR){
                cout << "Yes\n";
            }
            else{
                cout << "No\n";
            }
        }
    }

    return 0;
}
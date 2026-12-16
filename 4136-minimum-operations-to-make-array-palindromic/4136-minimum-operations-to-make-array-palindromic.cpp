class DisjointSet {
public:
    vector<int> rank, parent;
    DisjointSet(int n){
        rank.resize(n, 0);
        parent.resize(n);
        for(int i=0;i<n;i++){
            parent[i] = i;
        }
    }
    int findParent(int node){
        if(parent[node]==node) return node;
        return parent[node] = findParent(parent[node]);
    }
    void unionByRank(int u, int v){
        int pu = findParent(u);
        int pv = findParent(v);
        if(pu==pv) return;
        if(rank[pu]>rank[pv]){
            parent[pv] = pu;
        }
        else if(rank[pu]<rank[pv]){
            parent[pu] = pv;
        }
        else{
            parent[pu] = pv;
            rank[pv]++;
        }
    }
};
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        unordered_map<int, int> mp;
        int id = 0;
        for(int x : nums){
            if(!mp.count(x)){
                mp[x] = id;
                id++;
            }
        }
        DisjointSet ds(id);
        int ans = 0;
        for(int i=0;i<n/2;i++){
            int j = n-1-i;
            if(nums[i]!=nums[j]){
                int u = mp[nums[i]];
                int v = mp[nums[j]];
                if(ds.findParent(u)!=ds.findParent(v)){
                    ds.unionByRank(u,v);
                    ans++;
                }
            }
        }
        return ans;
    }
};
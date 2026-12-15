class DisjointSet {
public:
    vector<int> rank, parent;
    DisjointSet(int n){
        parent.resize(n);
        rank.resize(n, 0);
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
    long long countPairs(int n, vector<vector<int>>& edges) {
        DisjointSet ds(n);
        for(auto &it : edges){
            int u = it[0];
            int v = it[1];
            ds.unionByRank(u, v);
        }
        unordered_map<int, int> mp;
        for(int i=0;i<n;i++){
            int parentofi = ds.findParent(i);
            mp[parentofi]++;
        }
        long long remaining = n;
        long long cnt = 0;
        for(auto &it : mp){
            long long size = it.second;
            cnt += (size)*(remaining-size);
            remaining -= size;
        }
        return cnt;
    }
};
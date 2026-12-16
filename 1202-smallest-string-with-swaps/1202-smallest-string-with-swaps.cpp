class DisjointSet {
public:
    vector<int> parent, rank;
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
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DisjointSet ds(n);
        for(auto &it : pairs){
            int u = it[0];
            int v = it[1];
            ds.unionByRank(u, v);
        }
        unordered_map<int, vector<int>> mp;
        for(int i=0;i<n;i++){
            int root = ds.findParent(i);
            mp[root].push_back(i);
        }
        for(auto &it : mp){
            vector<int> indices = it.second;
            vector<char> temp;
            for(int idx : indices){
                temp.push_back(s[idx]);
            }
            sort(temp.begin(), temp.end());
            for(int i=0;i<indices.size();i++){
                s[indices[i]] = temp[i];
            }
        }
        return s;
    }
};
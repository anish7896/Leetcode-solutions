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
    void unionSet(int u, int v){
        int pu = findParent(u);
        int pv = findParent(v);
        if(pu==pv) return;
        if(pu>pv){
            parent[pu] = pv;
        }
        else{
            parent[pv] = pu;
        }
    }
};
class Solution {
public:
    string smallestEquivalentString(string s1, string s2, string baseStr) {
        DisjointSet ds(26);
        for(int i=0;i<s1.size();i++){
            ds.unionSet(s1[i]-'a', s2[i]-'a');
        }
        string ans = "";
        for(int i=0;i<baseStr.size();i++){
            int root = ds.findParent(baseStr[i]-'a');
            ans += char(root+'a');
        }
        return ans;
    }
};
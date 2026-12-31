class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<int> degree(n+2, 0);
        for(auto &it : edges){
            int u = it[0];
            int v = it[1];
            degree[u]++;
            degree[v]++;
        }
        int maxi = degree[0];
        int ans = 0;
        for(int i=1;i<=n+1;i++){
            if(degree[i]>maxi){
                maxi = degree[i];
                ans = i;
            }
        }
        return ans;
    }
};
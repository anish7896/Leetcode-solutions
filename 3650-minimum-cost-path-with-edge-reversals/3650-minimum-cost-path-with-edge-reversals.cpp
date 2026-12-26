class Solution {
public:
    int minCost(int n, vector<vector<int>>& edges) {
        vector<vector<pair<int, int>>> adj(n);
        for(auto &it : edges){
            int u = it[0];
            int v = it[1];
            int wt = it[2];
            adj[u].push_back({v, wt});
            adj[v].push_back({u, 2*wt});
        }
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        vector<int> dist(n, 1e9);
        dist[0] = 0;
        pq.push({0, 0});
        while(!pq.empty()){
            int wt = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            if(wt>dist[node]) continue;
            for(auto &it : adj[node]){
                int adjnode = it.first;
                int adjwt = it.second;
                if(wt+adjwt<dist[adjnode]){
                    dist[adjnode] = wt+adjwt;
                    pq.push({dist[adjnode], adjnode});
                }
            }
        }
        return dist[n-1]==1e9?-1:dist[n-1];
    }
};
class Solution {
public:
    bool check(int mid, vector<vector<pair<int, int>>>& adj, long long k){
        int n = adj.size();
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        vector<long long> dist(n, LLONG_MAX);
        dist[0] = 0;
        pq.push({0, 0});
        while(!pq.empty()){
            long long dis = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            if(dis>k) return false;
            if(node==n-1) return true;
            if(dist[node]<dis) continue;
            for(auto &it : adj[node]){
                int adjnode = it.first;
                int adjwt = it.second;
                if(adjwt<mid) continue;
                if(dis+adjwt<dist[adjnode]){
                    dist[adjnode] = dis+adjwt;
                    pq.push({dist[adjnode], adjnode});
                }
            }
        }
        return false;
    }
    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        int n = online.size();
        vector<vector<pair<int, int>>> adj(n);
        int lo = INT_MAX;
        int hi = INT_MIN;
        for(auto &it : edges){
            int u = it[0];
            int v = it[1];
            int wt = it[2];
            if(!online[u] || !online[v]) continue;
            adj[u].push_back({v, wt});
            lo = min(lo, wt);
            hi = max(hi, wt);
        }
        int ans = -1;
        while(lo<=hi){
            int mid = lo + (hi-lo)/2;
            if(check(mid, adj, k)){
                ans = mid;
                lo = mid+1;
            }
            else{
                hi = mid-1;
            }
        }
        return ans;        
    }
};
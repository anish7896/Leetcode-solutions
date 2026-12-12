class Solution {
public:
    int M = 1e9+7;
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int, int>>> adj(n);
        for(int i=0;i<roads.size();i++){
            int u = roads[i][0];
            int v = roads[i][1];
            int t = roads[i][2];
            adj[u].push_back({v, t});
            adj[v].push_back({u, t});
        }
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        vector<long long> time(n, LLONG_MAX);
        vector<int> ways(n, 0);
        ways[0] = 1;
        time[0] = 0;
        pq.push({0, 0});
        while(!pq.empty()){
            long long currtime = pq.top().first;
            int currnode = pq.top().second;
            pq.pop();
            if(currtime>time[currnode]) continue;
            for(auto &it : adj[currnode]){
                int adjnode = it.first;
                int adjtime = it.second;
                if(adjtime+currtime<time[adjnode]){
                    time[adjnode] = adjtime+currtime;
                    ways[adjnode] = ways[currnode];
                    pq.push({time[adjnode], adjnode});
                }
                else if(adjtime+currtime==time[adjnode]){
                    ways[adjnode] = (ways[adjnode] + ways[currnode]) % M;
                }
            }
        }
        return ways[n-1];
    }
};
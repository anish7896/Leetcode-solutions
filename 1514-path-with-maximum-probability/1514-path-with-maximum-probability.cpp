class Solution {
public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
        vector<vector<pair<int, double>>> adj(n);
        for(int i=0;i<edges.size();i++){
            int u = edges[i][0];
            int v = edges[i][1];
            double p = succProb[i];
            adj[u].push_back({v, p});
            adj[v].push_back({u, p});
        }
        priority_queue<pair<double, int>> pq;
        vector<double> prob(n, 0.0);
        prob[start_node] = 1.0;
        pq.push({1.0, start_node});
        while(!pq.empty()){
            double currprob = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            if(currprob<prob[node]) continue;
            for(auto &it : adj[node]){
                int adjnode = it.first;
                double edgeprob = it.second;
                if(prob[adjnode]<currprob*edgeprob){
                    prob[adjnode] = currprob*edgeprob;
                    pq.push({prob[adjnode], adjnode});
                }
            }
        }
        return prob[end_node];
    }
};
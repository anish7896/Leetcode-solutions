class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        priority_queue<pair<int, pair<int,int>>,vector<pair<int, pair<int,int>>>, greater<pair<int, pair<int,int>>>> pq;
        vector<vector<int>> time(n, vector<int>(n, 1e9));
        time[0][0] = grid[0][0];
        pq.push({grid[0][0], {0, 0}});
        int dr[] = {-1, 0, 1, 0};
        int dc[] = {0, 1, 0, -1};
        while(!pq.empty()){
            int t = pq.top().first;
            int row = pq.top().second.first;
            int col = pq.top().second.second;
            pq.pop();
            if(row==n-1 && col==n-1) return t;
            if(t>time[row][col]) continue;
            for(int i=0;i<4;i++){
                int nrow = row + dr[i];
                int ncol = col + dc[i];
                if(nrow>=0 && nrow<n && ncol>=0 && ncol<n){
                    int newt = max(grid[nrow][ncol], t);
                    if(newt<time[nrow][ncol]){
                        time[nrow][ncol] = newt;
                        pq.push({newt, {nrow, ncol}});
                    }
                }
            }
        }
        return -1;
    }
};
class Solution {
public:
    int solve(int idx, vector<vector<int>>& items, int budget, vector<int>& copies, int minprice, vector<vector<int>>& dp){
        if(idx<0) return budget/minprice;
        if(dp[idx][budget] != -1) return dp[idx][budget];
        int nottake = solve(idx-1, items, budget, copies, minprice, dp);
        int take = INT_MIN;
        if(items[idx][1]<=budget){
            take = 1 + copies[idx] + solve(idx-1, items, budget-items[idx][1], copies, minprice, dp);
        }
        return dp[idx][budget] = max(take, nottake);
    }
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> copies(n, 0);
        int minprice = INT_MAX;
        for(int i=0;i<n;i++){
            minprice = min(minprice, items[i][1]);
            int copy = 0;
            for(int j=0;j<n;j++){
                if(i==j) continue;
                if(items[j][0] % items[i][0] == 0) copy++;
            }
            copies[i] = copy;
        }
        vector<vector<int>> dp(n, vector<int>(budget+1, -1));
        return solve(n-1, items, budget, copies, minprice, dp);
    }
};
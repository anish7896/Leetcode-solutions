class Solution {
public:
    int solve(int idx, int buy, int k, vector<int>& prices, vector<vector<vector<int>>>& dp){
        if(idx == prices.size() || k==0) return 0;
        if(dp[idx][buy][k] != -1) return dp[idx][buy][k];
        int profit = 0;
        if(buy){
            int take = -prices[idx] + solve(idx+1, 0, k, prices, dp);
            int nottake = solve(idx+1, 1, k, prices, dp);
            profit = max(take, nottake);
        }
        else{
            int sell = prices[idx] + solve(idx+1, 1, k-1, prices, dp);
            int notsell = solve(idx+1, 0, k, prices, dp);
            profit = max(sell, notsell);
        }
        return dp[idx][buy][k] = profit;
    }
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(2, vector<int>(k+1, -1)));
        return solve(0, 1, k, prices, dp);
    }
};
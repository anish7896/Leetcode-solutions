class Solution {
public:
    int solve(int idx, int buy, int remaining, vector<int>& prices, vector<vector<vector<int>>>& dp){
        if(idx==prices.size() || remaining==0) return 0;
        if(dp[idx][buy][remaining] != -1) return dp[idx][buy][remaining];
        int profit = 0;
        if(buy){
            int take = -prices[idx] + solve(idx+1, 0, remaining, prices, dp);
            int nottake = solve(idx+1, 1, remaining, prices, dp); 
            profit = max(take, nottake);
        }
        else{
            int sell = prices[idx] + solve(idx+1, 1, remaining-1, prices, dp);
            int notsell = solve(idx+1, 0, remaining, prices, dp);
            profit = max(sell, notsell);
        }
        return dp[idx][buy][remaining] = profit;
    }
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(2, vector<int>(3, -1)));
        return solve(0, 1, 2, prices, dp);
    }
};
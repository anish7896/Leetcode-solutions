class Solution {
public:
    vector<string> states;
    vector<vector<int>> dp;
    int M = 1e9+7;
    void generate(string curr, char prev, int l, int m){
        if(l==m){
            states.push_back(curr);
            return;
        }
        for(char ch : {'R', 'G', 'B'}){
            if(ch==prev) continue;
            generate(curr+ch, ch, l+1, m);
        }
    }
    int solve(int rem, int prevIdx, int m){
        if(rem == 0) return 1;
        if(dp[rem][prevIdx] != -1) return dp[rem][prevIdx];
        int ways = 0;
        string prevState = states[prevIdx];
        for(int i=0;i<states.size();i++){
            if(i==prevIdx) continue;
            string currState = states[i];
            bool flag = true;
            for(int j=0;j<m;j++){
                if(prevState[j]==currState[j]){
                    flag = false;
                    break;
                }
            }
            if(flag){
                ways = (ways + solve(rem-1, i, m)) % M;
            }
        }
        return dp[rem][prevIdx] = ways;
    }
    int colorTheGrid(int m, int n) {
        generate("", '#', 0, m);
        int sz = states.size();
        dp.assign(n, vector<int>(sz, -1));
        int ans = 0;
        for(int i=0;i<states.size();i++){
            ans = (ans + solve(n-1, i, m)) % M;
        }
        return ans;
    }
};
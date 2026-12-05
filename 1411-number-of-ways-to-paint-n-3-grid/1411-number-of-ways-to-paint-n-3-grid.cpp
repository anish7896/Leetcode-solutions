class Solution {
public:
    vector<string> states;
    vector<vector<int>> dp;
    int M = 1e9+7;
    void generate(string curr, char prev, int l){
        if(l==3){
            states.push_back(curr);
            return;
        }
        for(char ch : {'R', 'Y', 'G'}){
            if(ch==prev) continue;
            generate(curr+ch, ch, l+1);
        }
    }
    int solve(int remaining, int prevIdx){
        if(remaining==0) return 1;
        if(dp[remaining][prevIdx] != -1) return dp[remaining][prevIdx];
        int ways = 0;
        string prevState = states[prevIdx];
        for(int i=0;i<states.size();i++){
            if(i==prevIdx) continue;
            string currState = states[i];
            bool flag = true;
            for(int j=0;j<3;j++){
                if(prevState[j]==currState[j]){
                    flag = false;
                    break;
                }
            }
            if(flag){
                ways = (ways + solve(remaining-1, i)) % M;
            }
        }
        return dp[remaining][prevIdx] = ways;
    }
    int numOfWays(int n) {
        generate("", '#', 0);
        dp.assign(n, vector<int>(states.size(), -1));
        int ans = 0;
        for(int i=0;i<states.size();i++){
            ans = (ans + solve(n-1, i)) % M;
        }
        return ans;
    }
};
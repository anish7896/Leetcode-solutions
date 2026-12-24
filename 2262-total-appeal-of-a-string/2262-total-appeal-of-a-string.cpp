class Solution {
public:
    long long appealSum(string s) {
        int n = s.length();
        long long ans = 0;
        vector<int> last(26, -1);
        for(int i=0;i<n;i++){
            int idx = s[i]-'a';
            int lastidx = last[idx];
            ans += 1LL*(i-lastidx)*(n-i);
            last[idx] = i;
        }
        return ans;
    }
};
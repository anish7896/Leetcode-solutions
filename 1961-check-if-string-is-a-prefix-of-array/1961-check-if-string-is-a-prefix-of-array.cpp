class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n = s.length();
        int m = words.size();
        string ans = "";
        int i = 0;
        while(ans.size()<=n && i<m){
            ans += words[i];
            if(ans==s) return true;
            i++;
        }
        return false;
    }
};
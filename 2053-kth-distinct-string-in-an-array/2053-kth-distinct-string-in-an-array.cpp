class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        int n = arr.size();
        unordered_map<string, int> mp;
        for(int i=0;i<n;i++){
            string s = arr[i];
            mp[s]++;
        }
        int cnt = 0;
        for(int i=0;i<n;i++){
            string s = arr[i];
            if(mp[s]>1) continue;
            cnt++;
            if(cnt==k) return s;
        }
        return "";
    }
};
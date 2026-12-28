class Solution {
public:
    int minLights(vector<int>& lights) {
        int ans = 0;
        int n = lights.size();
        vector<int> diff(n+1, 0);
        for(int i=0;i<n;i++){
            if(lights[i]>0){
                int l = max(0, i-lights[i]);
                int r = min(n-1, i+lights[i]);
                diff[l]++;
                if(r+1<n) diff[r+1]--;
            }
        }
        vector<int> visible(n, 0);
        int curr = 0;
        for(int i=0;i<n;i++){
            curr += diff[i];
            if(curr>0) visible[i] = 1;
        }
        int a = 0;
        for(int i=0;i<n;i++){
            if(visible[i] == 0){
                a++;
            }
            else{
                ans += (a+2)/3;
                a = 0;
            }
        }
        ans += (a+2)/3;
        return ans;
    }
};
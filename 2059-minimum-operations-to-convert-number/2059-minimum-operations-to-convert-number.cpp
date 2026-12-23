class Solution {
public:
    int minimumOperations(vector<int>& nums, int start, int goal) {
        if(start==goal) return 0;
        if (start<0 || start>1000) return -1;
        unordered_set<int> st;
        queue<pair<int, int>> q;
        q.push({start, 0});
        st.insert(start);
        while(!q.empty()){
            int curr = q.front().first;
            int steps = q.front().second;
            q.pop();
            if(curr==goal) return steps;
            for(int i=0;i<nums.size();i++){
                int add = curr+nums[i];
                int sub = curr-nums[i];
                int xr = curr^nums[i];
                if(add==goal || sub==goal || xr==goal) return steps+1;
                if(st.find(add)==st.end() && add>=0 && add<=1000){
                    q.push({add, steps+1});
                    st.insert(add);
                }
                if(st.find(sub)==st.end() && sub>=0 && sub<=1000){
                    q.push({sub, steps+1});
                    st.insert(sub);
                }
                if(st.find(xr)==st.end() && xr>=0 && xr<=1000){
                    q.push({xr, steps+1});
                    st.insert(xr);
                }
            }
        }
        return -1;
    }
};
class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        unordered_set<string> st(deadends.begin(), deadends.end());
        if(st.count(target) || st.count("0000")) return -1;
        queue<pair<string, int>> q;
        q.push({"0000", 0});
        st.insert("0000");
        while(!q.empty()){
            string curr = q.front().first;
            int steps = q.front().second;
            q.pop();
            if(curr==target) return steps;
            for(int i=0;i<4;i++){
                char ch = curr[i];
                char dec = ch=='0'?'9':ch-1;
                char inc = ch=='9'?'0':ch+1;
                curr[i] = dec;
                if(st.find(curr)==st.end()){
                    st.insert(curr);
                    q.push({curr, steps+1});
                }
                curr[i] = inc;
                if(st.find(curr)==st.end()){
                    st.insert(curr);
                    q.push({curr, steps+1});
                }
                curr[i] = ch;
            }
        }
        return -1;
    }
};
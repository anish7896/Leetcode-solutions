class Solution {
public:
    string rotate(string& s, int b){
        reverse(s.begin(), s.end());
        reverse(s.begin(), s.begin()+b);
        reverse(s.begin()+b, s.end());
        return s;
    }
    string findLexSmallestString(string s, int a, int b) {
        queue<string> q;
        unordered_set<string> st;
        q.push(s);
        st.insert(s);
        string ans = s;
        while(!q.empty()){
            string curr = q.front();
            q.pop();
            ans = min(ans, curr);
            string add = curr;
            for(int i=1;i<curr.size();i+=2){
                add[i] = (add[i]-'0'+a) % 10 + '0';
            }
            if(st.find(add)==st.end()){
                st.insert(add);
                q.push(add);
            }
            string rotated = curr;
            rotated = rotate(rotated, b);
            if(st.find(rotated)==st.end()){
                st.insert(rotated);
                q.push(rotated);
            }
        }
        return ans;
    }
};
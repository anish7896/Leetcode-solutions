class Solution {
public:
    int slidingPuzzle(vector<vector<int>>& board) {
        string start = "";
        for(int i=0;i<2;i++){
            for(int j=0;j<3;j++){
                start += to_string(board[i][j]);
            }
        }
        string target = "123450";
        queue<pair<string, int>> q;
        unordered_set<string> st;
        q.push({start, 0});
        st.insert(start);
        unordered_map<int, vector<int>> mp;
        mp[0] = {1, 3};
        mp[1] = {0, 2, 4};
        mp[2] = {1, 5};
        mp[3] = {0, 4};
        mp[4] = {1, 3, 5};
        mp[5] = {2, 4};
        while(!q.empty()){
            string curr = q.front().first;
            int steps = q.front().second;
            q.pop();
            if(curr==target) return steps;
            int index = curr.find('0');
            for(int swapIdx : mp[index]){
                string temp = curr;
                swap(temp[index], temp[swapIdx]);
                if(st.find(temp)==st.end()){
                    st.insert(temp);
                    q.push({temp, steps+1});
                }
            }
        }
        return -1;
    }
};
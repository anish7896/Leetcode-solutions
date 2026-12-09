class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        unordered_map<string, vector<string>> adj;
        unordered_map<string, int> indegree;
        int n = recipes.size();
        for(int i=0;i<n;i++){
            indegree[recipes[i]] = ingredients[i].size();
            for(string &s : ingredients[i]){
                adj[s].push_back(recipes[i]);
            }
        }
        queue<string> q;
        for(string& supply : supplies){
            q.push(supply);
        }
        vector<string> ans;
        for(string& rec : recipes){
            if(indegree[rec]==0){
                ans.push_back(rec);
                q.push(rec);
            }
        }
        while(!q.empty()){
            string curr = q.front();
            q.pop();
            for(string& recipe: adj[curr]){
                indegree[recipe]--;
                if(indegree[recipe]==0){
                    ans.push_back(recipe);
                    q.push(recipe);
                }
            }
        }
        return ans;
    }
};
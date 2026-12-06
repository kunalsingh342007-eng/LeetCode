class Solution {
    private:
    void dfs(int u, unordered_map<int, vector<int>>& adj, vector<vector<int>>& result) {
      
        auto& neighbors = adj[u];
        
        while (!neighbors.empty()) {
            int v = neighbors.back();
            neighbors.pop_back();
            
            dfs(v, adj, result);
            
            result.push_back({u, v});
        }
    }

public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> inDegree, outDegree;
        
        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }
        
        
        int startNode = pairs[0][0];
        for (const auto& [node, out] : outDegree) {
            if (out - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }
        
        
        vector<vector<int>> result;
        dfs(startNode, adj, result);
        
    
        reverse(result.begin(), result.end());
        return result;
    } 
    
};
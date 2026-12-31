class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<vector<int>> adj(n + 2);
        for (auto& it : edges) {
            int u = it[0];
            int v = it[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        for (int i = 1; i < adj.size(); i++) {
            if (adj[i].size() == n)
                return i;
        }
        return -1;
    }
};
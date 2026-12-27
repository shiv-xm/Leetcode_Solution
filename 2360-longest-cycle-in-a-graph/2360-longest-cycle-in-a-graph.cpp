class Solution {
public:
    int res = -1;
    void dfs(int node, vector<int>& edges, vector<bool>& vis,
             vector<int>& cnt, vector<bool>& inPath) {

        vis[node] = true;
        inPath[node] = true;

        int v = edges[node];

        if(v != -1) {
            if(!vis[v]) {
                cnt[v] = cnt[node] + 1;
                dfs(v, edges, vis, cnt, inPath);
            }
            else if(inPath[v]) {
                int len = cnt[node] - cnt[v] + 1;
                res = max(res, len);
            }
        }

        inPath[node] = false;
    }

    int longestCycle(vector<int>& edges) {
        int n = edges.size();

        res = -1;

        vector<bool> vis(n, false);
        vector<int> cnt(n, 1);
        vector<bool> inPath(n, false);

        for(int i = 0; i < n; i++) {
            if(!vis[i]) {
                dfs(i, edges, vis, cnt, inPath);
            }
        }

        return res;
    }
};
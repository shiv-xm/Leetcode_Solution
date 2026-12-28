class Solution {
public:
    unordered_map<Node*, Node*> mp;

    void bfs(Node* node) {
        queue<Node*> q;

        q.push(node);
        mp[node] = new Node(node->val);

        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();

            for (Node* v : curr->neighbors) {
                if (mp.find(v) == mp.end()) {
                    mp[v] = new Node(v->val);
                    q.push(v);
                }

                mp[curr]->neighbors.push_back(mp[v]);
            }
        }
    }

    Node* cloneGraph(Node* node) {
        if (node == NULL) return NULL;

        mp.clear();
        bfs(node);

        return mp[node];
    }
};
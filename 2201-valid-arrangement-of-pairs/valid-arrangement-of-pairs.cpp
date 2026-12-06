class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg;          // outdegree - indegree
        adj.reserve(pairs.size() * 2);
        deg.reserve(pairs.size() * 2);

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            deg[p[0]]++;
            deg[p[1]]--;
        }

        // Start at the node with out - in == 1 if it exists (Euler path),
        // otherwise anywhere (Euler circuit).
        int start = pairs[0][0];
        for (auto& [node, d] : deg) {
            if (d == 1) { start = node; break; }
        }

        // Iterative Hierholzer
        vector<int> path;
        path.reserve(pairs.size() + 1);
        stack<int> st;
        st.push(start);

        while (!st.empty()) {
            int u = st.top();
            auto it = adj.find(u);
            if (it != adj.end() && !it->second.empty()) {
                int v = it->second.back();
                it->second.pop_back();        // use the edge u -> v
                st.push(v);
            } else {
                path.push_back(u);            // dead end: add to path
                st.pop();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            ans.push_back({path[i], path[i + 1]});
        }
        return ans;
    }
};
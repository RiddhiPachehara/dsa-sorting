class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDegree, inDegree;
        
        adj.reserve(pairs.size());
        outDegree.reserve(pairs.size());
        inDegree.reserve(pairs.size());
        
        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }
        
        int startNode = pairs[0][0];
        for (const auto& entry : outDegree) {
            int node = entry.first;
            if (entry.second - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }
        
        vector<int> path;
        path.reserve(pairs.size() + 1);
        stack<int> st;
        st.push(startNode);
        
        while (!st.empty()) {
            int u = st.top();
            auto& neighbors = adj[u];
            if (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                st.push(v);
            } else {
                path.push_back(u);
                st.pop();
            }
        }
        
        reverse(path.begin(), path.end());
        
        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            result.push_back({path[i], path[i + 1]});
        }
        
        return result;
    }
};

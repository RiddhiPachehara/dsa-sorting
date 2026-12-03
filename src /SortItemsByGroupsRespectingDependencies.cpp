class Solution {
private:
    vector<int> topologicalSort(const vector<vector<int>>& graph, vector<int>& inDegree, const vector<int>& nodes) {
        queue<int> q;
        for (int node : nodes) {
            if (inDegree[node] == 0) {
                q.push(node);
            }
        }
        
        vector<int> res;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            res.push_back(u);
            
            for (int v : graph[u]) {
                inDegree[v]--;
                if (inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        if (res.size() != nodes.size()) return {}; // Cycle detected
        return res;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroup = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroup++;
            }
        }
        int totalGroups = nextGroup;
        
        vector<vector<int>> itemGraph(n);
        vector<int> itemInDegree(n, 0);
        
        vector<vector<int>> groupGraph(totalGroups);
        vector<int> groupInDegree(totalGroups, 0);
        vector<unordered_set<int>> groupAdj(totalGroups);
        
        for (int u = 0; u < n; ++u) {
            int uGroup = group[u];
            for (int v : beforeItems[u]) {
                int vGroup = group[v];
                
                itemGraph[v].push_back(u);
                itemInDegree[u]++;
                
                if (uGroup != vGroup) {
                    if (groupAdj[vGroup].find(uGroup) == groupAdj[vGroup].end()) {
                        groupAdj[vGroup].insert(uGroup);
                        groupGraph[vGroup].push_back(uGroup);
                        groupInDegree[uGroup]++;
                    }
                }
            }
        }
        
        vector<int> allGroups(totalGroups);
        for (int i = 0; i < totalGroups; ++i) allGroups[i] = i;
        vector<int> sortedGroups = topologicalSort(groupGraph, groupInDegree, allGroups);
        if (sortedGroups.empty()) return {};
        
        vector<int> allItems(n);
        for (int i = 0; i < n; ++i) allItems[i] = i;
        vector<int> sortedItems = topologicalSort(itemGraph, itemInDegree, allItems);
        if (sortedItems.empty()) return {};
        
        vector<vector<int>> buckets(totalGroups);
        for (int item : sortedItems) {
            buckets[group[item]].push_back(item);
        }
        
        vector<int> result;
        for (int g : sortedGroups) {
            for (int item : buckets[g]) {
                result.push_back(item);
            }
        }
        
        return result;
    }
};

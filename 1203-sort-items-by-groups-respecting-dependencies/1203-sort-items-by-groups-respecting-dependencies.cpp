
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Graphs and indegree arrays
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                // Item dependency: prev -> i
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort using Kahn's algorithm
        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree) {

            queue<int> q;
            vector<int> order;

            for (int i = 0; i < indegree.size(); i++) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                order.push_back(u);

                for (int v : graph[u]) {
                    indegree[v]--;

                    if (indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            return order;
        };

        // Sort groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        // Check for group-level cycle
        if (groupOrder.size() != m) {
            return {};
        }

        // Sort items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        // Check for item-level cycle
        if (itemOrder.size() != n) {
            return {};
        }

        // Group items according to their topological order
        vector<vector<int>> orderedItems(m);

        for (int item : itemOrder) {
            orderedItems[group[item]].push_back(item);
        }

        // Construct final answer following group order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : orderedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};


class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Ungrouped items ko unique group do
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Har group ke items collect karo
        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Step 3: Dono graphs aur indegree arrays
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                if (group[i] == group[j]) {
                    itemGraph[j].push_back(i);
                    itemIndegree[i]++;
                } else {
                    groupGraph[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological Sort helper
        auto topoSort = [&](vector<vector<int>>& graph,
                            vector<int> indegree,
                            vector<int> nodes) {
            queue<int> q;

            for (int node : nodes) {
                if (indegree[node] == 0) {
                    q.push(node);
                }
            }

            vector<int> order;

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

            if (order.size() != nodes.size()) {
                return vector<int>{};
            }

            return order;
        };

        // Step 5: Groups ko topologically sort karo
        vector<int> allGroups(m);
        iota(allGroups.begin(), allGroups.end(), 0);

        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, allGroups);

        if (groupOrder.size() != m) {
            return {};
        }

        // Step 6: Har group ke items sort karke combine karo
        vector<int> answer;

        for (int g : groupOrder) {
            vector<int> itemOrder =
                topoSort(itemGraph, itemIndegree, groupItems[g]);

            if (itemOrder.size() != groupItems[g].size()) {
                return {};
            }

            for (int item : itemOrder) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};


class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        int totalGroups = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups;
                totalGroups++;
            }
        }

     
        vector<vector<int>> groupGraph(totalGroups);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(totalGroups, 0);
        vector<int> itemIndegree(n, 0);


        vector<vector<int>> itemsInGroup(totalGroups);

        for (int i = 0; i < n; i++) {
            itemsInGroup[group[i]].push_back(i);
        }

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                if (group[prev] != group[i]) {

                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }

                else {

                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
            }
        }

        queue<int> q;

        for (int i = 0; i < totalGroups; i++) {
            if (groupIndegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> groupOrder;

        while (!q.empty()) {

            int u = q.front();
            q.pop();

            groupOrder.push_back(u);

            for (int v : groupGraph[u]) {

                groupIndegree[v]--;

                if (groupIndegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        if (groupOrder.size() != totalGroups) {
            return {};
        }

        vector<int> ans;

        for (int g : groupOrder) {

            queue<int> itemQueue;

           
            for (int item : itemsInGroup[g]) {

                if (itemIndegree[item] == 0) {
                    itemQueue.push(item);
                }
            }

            int count = 0;

            while (!itemQueue.empty()) {

                int u = itemQueue.front();
                itemQueue.pop();

                ans.push_back(u);
                count++;

                for (int v : itemGraph[u]) {

                    itemIndegree[v]--;

                    if (itemIndegree[v] == 0) {
                        itemQueue.push(v);
                    }
                }
            }

            if (count != itemsInGroup[g].size()) {
                return {};
            }
        }

        return ans;
    }
};

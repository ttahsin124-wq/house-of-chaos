
class Solution {
public:

    vector<int> parent;
    vector<int> sz;
    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }
    void unite(int a, int b) {

        a = find(a);
        b = find(b);

        if (a == b) {
            return;
        }

        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> ans;
        for (auto &req : requests) {

            int u = req[0];
            int v = req[1];

            int pu = find(u);
            int pv = find(v);
            if (pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool allowed = true;
            for (auto &r : restrictions) {

                int x = r[0];
                int y = r[1];

                int px = find(x);
                int py = find(y);
                if ((pu == px && pv == py) ||
                    (pu == py && pv == px)) {

                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                unite(pu, pv);
                ans.push_back(true);
            }
            else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};

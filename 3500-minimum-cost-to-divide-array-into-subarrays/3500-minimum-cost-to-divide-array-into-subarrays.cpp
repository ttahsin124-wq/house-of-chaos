
class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll get(ll x) {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m) >=
               (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> P(n + 1, 0), Q(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            P[i] = P[i - 1] + nums[i - 1];
            Q[i] = Q[i - 1] + cost[i - 1];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> prev(n + 1, INF), curr(n + 1, INF);

        prev[0] = 0;

        ll ans = INF;

        for (int i = 1; i <= n; i++) {
            deque<Line> dq;

            fill(curr.begin(), curr.end(), INF);

            for (int j = i; j <= n; j++) {

                int p = j - 1;

                if (prev[p] != INF) {
                    Line line = {-Q[p], prev[p]};

                    while (dq.size() >= 2 &&
                           bad(dq[dq.size() - 2],
                               dq.back(), line)) {
                        dq.pop_back();
                    }

                    dq.push_back(line);
                }

                ll x = P[j] + 1LL * k * i;

                while (dq.size() >= 2 &&
                       dq[0].get(x) >= dq[1].get(x)) {
                    dq.pop_front();
                }

                if (!dq.empty()) {
                    curr[j] = x * Q[j] + dq.front().get(x);
                }
            }

            ans = min(ans, curr[n]);

            prev.swap(curr);
        }

        return ans;
    }
};

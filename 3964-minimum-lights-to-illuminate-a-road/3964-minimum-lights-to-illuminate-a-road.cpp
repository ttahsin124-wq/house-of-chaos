class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                diff[max(0, i - lights[i])]++;
                diff[min(n - 1, i + lights[i]) + 1]--;
            }
        }

        for (int i = 1; i < n; i++) diff[i] += diff[i - 1];

        int count = 0;
        for (int i = 0; i < n; ) {
            if (diff[i] > 0) {
                i++;
            } else {
                count++;   
                i += 3;    
            }
        }
        return count;
    }
};
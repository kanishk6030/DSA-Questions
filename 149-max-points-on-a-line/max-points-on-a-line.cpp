class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();
        int ans = 1;

        for (int i = 0; i < n; i++) {
            map<pair<int, int>, int> mp;

            for (int j = i + 1; j < n; j++) {

                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];

                int g = gcd(abs(dx), abs(dy));

                dx /= g;
                dy /= g;

                // Normalize the direction
                if (dx < 0 || (dx == 0 && dy < 0)) {
                    dx = -dx;
                    dy = -dy;
                }

                mp[{dy, dx}]++;

                ans = max(ans, mp[{dy, dx}] + 1);
            }
        }

        return ans;
    }
};
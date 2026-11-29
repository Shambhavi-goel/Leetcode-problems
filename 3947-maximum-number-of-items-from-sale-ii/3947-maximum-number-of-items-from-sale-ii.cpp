
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);

        for(auto &it : items)
            freq[it[0]]++;

        vector<int> cnt(n + 1, 0);

        for(int f = 1; f <= n; f++) {
            for(int j = f; j <= n; j += f) {
                cnt[f] += freq[j];
            }
        }

        int minPrice = INT_MAX;

        for(auto &it : items)
            minPrice = min(minPrice, it[1]);

        sort(items.begin(), items.end(), [](vector<int>& a, vector<int>& b) {
            return a[1] < b[1];
        });

        long long ans = 0;
        long long rem = budget;

        for(auto &it : items) {
            int f = it[0];
            int p = it[1];

            if(p >= 2LL * minPrice)
                break;

            int gain = cnt[f] - 1;

            if(gain <= 0)
                continue;

            long long take = min((long long)gain, rem / p);

            ans += 2 * take;
            rem -= take * p;
        }

        ans += rem / minPrice;

        return ans;
    }
};

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Simple, easy-to-follow Weighted Activity Scheduling (O(n^2) DP)
// This keeps the input style you used originally (interactive).
// Steps:
// 1) Read activities (start, end, value)
// 2) Sort by finish time
// 3) dp[i] = best value using activities up to index i (0-based)
// 4) For each i, find last compatible j < i (linear scan) and do
//    dp[i] = max(dp[i-1], value[i] + (j!=-1 ? dp[j] : 0))
// 5) Reconstruct chosen activities by tracing decisions

struct Activity {
    int s; // start
    int e; // end (finish)
    int v; // value (profit)
    int id; // original input index (1-based)
};

int weightedActivity(int n, vector<Activity> &a) {
    if (n == 0) return 0;

    // Sort by finish time
    sort(a.begin(), a.end(), [](const Activity &A, const Activity &B) {
        if (A.e != B.e) return A.e < B.e;
        return A.s < B.s;
    });

    // dp[i] = best total value using activities[0..i]
    vector<int> dp(n, 0);
    dp[0] = a[0].v;

    for (int i = 1; i < n; ++i) {
        // Option 1: include activity i
        int includeValue = a[i].v;

        // find last activity j (< i) that is compatible (a[j].e <= a[i].s)
        int j = i - 1;
        while (j >= 0 && a[j].e > a[i].s) --j;

        if (j != -1) includeValue += dp[j];

        // Option 2: exclude activity i
        int excludeValue = dp[i-1];

        dp[i] = max(includeValue, excludeValue);
    }

    // Reconstruct chosen activities (original ids) by tracing decisions
    vector<int> chosen;
    int i = n - 1;
    while (i >= 0) {
        int includeValue = a[i].v;
        int j = i - 1;
        while (j >= 0 && a[j].e > a[i].s) --j;
        if (j != -1) includeValue += dp[j];

        int excludeValue = (i - 1 >= 0) ? dp[i-1] : 0;

        if (includeValue > excludeValue) {
            chosen.push_back(a[i].id);
            i = j; // jump to last compatible
        } else {
            --i;
        }
    }

    reverse(chosen.begin(), chosen.end());

    // Print results
    cout << "Sorted activities (start end value id):\n";
    for (const auto &act : a) cout << act.s << ' ' << act.e << ' ' << act.v << " id=" << act.id << '\n';

    cout << "\nMaximum total value = " << dp[n-1] << '\n';
    cout << "Chosen activity ids (in chronological order):";
    for (int id : chosen) cout << ' ' << id;
    cout << '\n';

    return dp[n-1];
}

int main() {
    // Auto input example (no prompts). Change these activities if you want different tests.
    vector<Activity> a = {
        // start, end, value, id
        {1, 3, 5, 1},
        {2, 5, 6, 2},
        {4, 6, 5, 3},
        {6, 7, 4, 4},
        {5, 8, 11,5},
        {7, 9, 2, 6}
    };

    int n = (int)a.size();
    weightedActivity(n, a);
    return 0;
}

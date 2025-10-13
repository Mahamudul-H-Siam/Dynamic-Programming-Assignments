#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Activity {
    int s;
    int e; 
    int v;
    int id; 
};

int weightedActivity(int n, vector<Activity> &a) {
    if (n == 0) return 0;

    sort(a.begin(), a.end(), [](const Activity &A, const Activity &B) {
        if (A.e != B.e) return A.e < B.e;
        return A.s < B.s;
    });

    vector<int> dp(n, 0);
    dp[0] = a[0].v;

    for (int i = 1; i < n; ++i) {
        int includeValue = a[i].v;

        int j = i - 1;
        while (j >= 0 && a[j].e > a[i].s) --j;

        if (j != -1) includeValue += dp[j];

        int excludeValue = dp[i-1];

        dp[i] = max(includeValue, excludeValue);
    }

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
            i = j;
        } else {
            --i;
        }
    }

    reverse(chosen.begin(), chosen.end());

    cout << "Maximum total value = " << dp[n-1] << '\n';
    cout << "Chosen activity ids (in chronological order):";
    for (int id : chosen) cout << ' ' << id;
    cout << '\n';

    return dp[n-1];
}

int main() {
    vector<Activity> a = {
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

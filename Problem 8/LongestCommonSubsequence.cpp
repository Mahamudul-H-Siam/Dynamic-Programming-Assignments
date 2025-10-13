#include <iostream>
#include <algorithm>
using namespace std;

const int MAX = 100;
int startTime[MAX], endTime[MAX], profit[MAX];
int dp[MAX][MAX];
int n;

bool isCompatible(int i, int j) {
    return endTime[i] <= startTime[j];
}

void sortByEndTime() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (endTime[i] > endTime[j]) {
                swap(startTime[i], startTime[j]);
                swap(endTime[i], endTime[j]);
                swap(profit[i], profit[j]);
            }
        }
    }
}

int weightedActivity() {
    sortByEndTime();

    for (int i = 0; i < n; i++) dp[i][i] = profit[i];
    for (int length = 2; length <= n; length++) {  
        for (int i = 0; i <= n - length; i++) {
            int j = i + length - 1;

            int excludeLast = dp[i][j - 1];

            int includeLast = profit[j];
            int k = -1;

            for (int p = j - 1; p >= i; p--) {
                if (isCompatible(p, j)) {
                    k = p;
                    break;
                }
            }

            if (k != -1) includeLast += dp[i][k];

            dp[i][j] = max(excludeLast, includeLast);
        }
    }

    return dp[0][n - 1];
}

int main() {
    cout << "Enter number of activities: ";
    cin >> n;

    cout << "Enter start, end, and profit for each activity:\n";
    for (int i = 0; i < n; i++) {
        cin >> startTime[i] >> endTime[i] >> profit[i];
    }

    int result = weightedActivity();
    cout << "\nMaximum total profit = " << result << endl;

    return 0;
}

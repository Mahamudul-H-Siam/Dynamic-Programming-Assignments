#include <iostream>
using namespace std;

int main() {
    int arr[] = {3, 34, 4, 12, 5, 2};
    int n = 6;
    int target = 9;

    bool dp[7][10];

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= target; j++) {
            if (j == 0) dp[i][j] = true;
            else if (i == 0) dp[i][j] = false;
            else dp[i][j] = false;
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= target; j++) {
            if (dp[i-1][j]) {
                dp[i][j] = true;
            } else if (arr[i-1] <= j) {
                dp[i][j] = dp[i-1][j - arr[i-1]];
            }
        }
    }

    if (dp[n][target] == false) {
        cout << "No subset with target sum exists.\n";
    } else {
        cout << "A subset with the target sum exists.\n";
        cout << "One possible subset: ";

        int i = n;
        int j = target;
        while (i > 0 && j > 0) {
            if (!dp[i-1][j]) {
                cout << arr[i-1] << " ";
                j -= arr[i-1];
            }
            i--;
        }
        cout << endl;
    }

    return 0;
}

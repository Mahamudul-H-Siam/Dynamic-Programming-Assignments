#include <iostream>
#include <vector>
#include <string>
using namespace std;

int lcs_length(const string &s1, const string &s2)
{
    int m = (int)s1.size();
    int n = (int)s2.size();
    if (m == 0 || n == 0)
    {
        return 0;
    }

    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            if (s1[i - 1] == s2[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                if (dp[i - 1][j] > dp[i][j - 1])
                {
                    dp[i][j] = dp[i - 1][j];
                }
                else
                {
                    dp[i][j] = dp[i][j - 1];
                }
            }
        }
    }

    return dp[m][n];
}

int main()
{
    string s1 = "ABCBDAB";
    string s2 = "BDCABA";

    cout << "String 1: " << s1 << '\n';
    cout << "String 2: " << s2 << '\n';
    cout << "LCS length: " << lcs_length(s1, s2) << '\n';

    return 0;
}
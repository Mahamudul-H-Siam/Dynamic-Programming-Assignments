#include <iostream>
#include <algorithm>
using namespace std;

const int MAX = 100;
struct Activity
{
    int s, e, v;
};

int dp[MAX][MAX];
Activity acts[MAX];
int n;
bool compatible(int a, int b)
{
    return acts[a].e <= acts[b].s;
}

int weightedActivitySimple()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            dp[i][j] = 0;
        }
    }
    for (int i = 0; i < n; i++)
    {
        dp[i][i] = acts[i].v;
    }

    for (int len = 2; len <= n; len++)
    {
        for (int i = 0; i + len - 1 < n; i++)
        {
            int j = i + len - 1;
            int best = dp[i][j - 1];
            int take = acts[j].v;
            int k = -1;
            for (int x = j - 1; x >= i; x--)
            {
                if (compatible(x, j))
                {
                    k = x;
                    break;
                }
            }
            if (k != -1)
                take += dp[i][k];
            dp[i][j] = max(best, take);
        }
    }

    return dp[0][n - 1];
}

int main()
{

    n = 6;
    acts[0] = {1, 3, 5};
    acts[1] = {2, 5, 6};
    acts[2] = {4, 6, 5};
    acts[3] = {6, 7, 4};
    acts[4] = {5, 8, 11};
    acts[5] = {7, 9, 2};

    sort(acts, acts + n, [](const Activity &a, const Activity &b)
        {
        if (a.e != b.e)
            return a.e < b.e;
        return a.s < b.s;
    });

    int result = weightedActivitySimple();
    cout << "Maximum total profit = " << result << '\n';
    return 0;
}
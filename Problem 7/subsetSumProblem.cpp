#include<iostream>
using namespace std;
 
bool subset_sum(int a[],int n, int sum)
{
    bool dp[n+1][sum+1];
 
    int i,j;
    for(i=0;i<=n;i++)
        dp[i][0]=true;
 
    for(j=1;j<=sum;j++)
        dp[0][j]=false;
 
    for(i=1;i<=n;i++)
    {
        for(j=1;j<=sum;j++)
        {
            if(dp[i-1][j]==true)
                dp[i][j]=true;
 
            else
            {
                if(a[i-1]>j)
                    dp[i][j]=false;
                else
                    dp[i][j]=dp[i-1][j-a[i-1]];
            }
        }
    }

    return dp[n][sum];
}
 
int main()
{
    int a_example[] = {3, 34, 4, 12, 5, 2};
    int n = sizeof(a_example) / sizeof(a_example[0]);
    int sum = 9;

    cout << "Sum to find: " << sum << "\n";
    cout << "Array (size " << n << "): ";
    for (int i = 0; i < n; ++i) cout << a_example[i] << (i+1<n ? ", " : "\n");

    bool result = subset_sum(a_example, n, sum);

    if (result)
        cout << "Subset with the given sum was found." << endl;
    else
        cout << "No subset with the given sum exists." << endl;

    return 0;
}
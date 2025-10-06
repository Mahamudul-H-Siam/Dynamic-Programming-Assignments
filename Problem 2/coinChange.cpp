#include <iostream>
using namespace std;
int coinChange(int coins[], int n, int amount){
    int dp[amount+ 1];
    for (int i= 0; i<= amount; i++){
        dp[i]= amount+ 1;
    }
    dp[0]= 0;
    for(int i= 1; i<= amount; i++){
        for(int j= 0; j< n; j++){
            if(i- coins[j]>= 0){
                if(dp[i- coins[j]]+ 1< dp[i]){
                    dp[i]= dp[i- coins[j]]+ 1;
                }
            }
        }
    }
    if(dp[amount]== amount+ 1)
        return -1;
    else
        return dp[amount];
}

int main(){
    int coins[]= {1, 2, 5};
    int n= sizeof(coins)/ sizeof(coins[0]);
    int amount= 11;

    int result= coinChange(coins, n, amount);

    if(result!= -1){
        cout<< "Minimum coins required: "<< result<< endl;
    } 
    else{
        cout<< "Cannot make the amount with given coins."<< endl;
    }

    return 0;
}

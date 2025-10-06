#include <iostream>
#include <vector>
using namespace std;

int rodCutting(const vector<int>& prices, int rodLength){
    vector<int> dp(rodLength+ 1, 0);

    for(int len= 1; len<= rodLength; len++){
        int bestPriceForLen= 0;
        for(int cut= 1; cut<= len; cut++){
            int priceOfFirstPiece= prices[cut- 1];
            int priceRemaining= dp[len- cut];
            int totalPrice= priceOfFirstPiece+ priceRemaining;

            if (totalPrice> bestPriceForLen){
                bestPriceForLen= totalPrice;
            }
        }
        dp[len]= bestPriceForLen;
    }
    return dp[rodLength];
}

int main(){
    int rodLength= 8;
    vector<int> prices= {1, 5, 8, 9, 10, 17, 19, 20};

    int maxProfit= rodCutting(prices, rodLength);
    cout<< "Maximum Profit= "<< maxProfit<< endl;

    return 0;
}

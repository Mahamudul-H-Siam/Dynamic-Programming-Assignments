#include <iostream>
using namespace std;

int tab[1000][1000];

int knapsackTabulation(int weight[], int profit[], int n, int W)
{
    for(int i= 0; i<= n; i++){
        for(int j= 0; j<= W; j++){
            if(i== 0 || j== 0){
                tab[i][j]= 0;
            }
            else{
                if(weight[i- 1]<= j){
                    int included= profit[i- 1] + tab[i- 1][j- weight[i- 1]];
                    int excluded= tab[i- 1][j];
                    tab[i][j]= max(included, excluded);
                }
                else{
                    tab[i][j]= tab[i - 1][j];
                }
            }
        }
    }
    return tab[n][W];
}

int main(){
    int weight[]= {2, 1, 3, 2};
    int profit[]= {12, 10, 20, 15};
    int n= sizeof(weight)/ sizeof(weight[0]);
    int W= 5;

    int maxProfit= knapsackTabulation(weight, profit, n, W);
    cout<< "Maximum Profit= " << maxProfit<< endl;

    return 0;
}

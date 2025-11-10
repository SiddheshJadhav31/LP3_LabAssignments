/*
Write a program to solve a 0-1 Knapsack problem using dynamic programming or branch and bound strategy.
*/
#include <iostream>
#include <vector>
using namespace std;

/*-------------------------------------------------------------------*/
int f(int ind, int W, vector<int> &wt, vector<int> &val){
    if(ind == 0){
        if(wt[0] <= W){
            return val[0];
        }else return 0;
    }

    int not_take = 0 + f(ind-1,W,wt,val);
    int take = INT_MIN;
    if(wt[ind] <= W){
        take = val[ind] + f(ind-1,W-wt[ind],wt,val);
    }

    return max(take,not_take);
}

int knapsack(vector<int> &wt, vector<int> &val, int maxW, int n){
    return f(n-1,maxW,wt,val);
}
/*-------------------------------------------------------------------*/
/* DP - memoisation */

int f2(int ind, int W, vector<int> &wt, vector<int> &val, vector<vector<int >> &dp){
    if(ind == 0){
        if(wt[0] <= W){
            return val[0];
        }else return 0;
    }

    if(dp[ind][W] != -1) return dp[ind][W];
    int not_take = 0 + f2(ind-1,W,wt,val,dp);
    int take = INT_MIN;
    if(wt[ind] <= W){
        take = val[ind] + f2(ind-1,W-wt[ind],wt,val,dp);
    }

    return dp[ind][W] = max(take,not_take);
}

int knapsack2(vector<int> &wt, vector<int> &val, int maxW, int n){
    vector<vector<int >> dp(n, vector<int>(maxW + 1,-1));
    return f2(n-1,maxW,wt,val,dp);
}

/*-------------------------------------------------------------------*/
/* DP - tabulation */

int knapsack3(vector<int> &wt, vector<int> &val, int maxW, int n){
    vector<vector<int >> dp(n, vector<int>(maxW + 1,-1));

    for(int W = wt[0];  W <= maxW; W++ ){
        dp[0][W] = val[0];
    }

    for(int ind = 1; ind < n; ind++){
        for(int W = 0; W<= maxW; W++){
            int notTake = 0 + dp[ind-1][W];
            int take = INT_MIN;
            if(wt[ind] <= W){
                take = val[ind] + dp[ind-1][W-wt[ind]];
            }
            dp[ind][W] = max(take,notTake);
        }
    }

    return dp[n-1][maxW];
}


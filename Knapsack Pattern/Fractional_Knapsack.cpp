#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

//comparator
static bool compare(vector<int>&a,vector<int>& b){
    int a1 = ((double)a[0])/a[1];
    int b1 = ((double)b[0])/b[1];
    return a1>b1;
}

double fractional_Knapsack(vector<vector<int>>& items,int capacity){
    double total = 0;
    //sort all the items according to their unit value;
    sort(items.begin(),items.end(),compare);
    
    for(auto& item:items){
        int val = item[0];
        int wt = item[1];
        if(wt<capacity){
            total+=val;
            capacity-=wt;
        }else{
            total+= ((double)val/wt)*capacity;
            break;
        }
    }
    return total;
}
int main(){
    vector<vector<int>> sack = {
        {60,10},
        {100,20},
        {120,30},
        {80,40},
        {150,15}
    };
    cout << "the total amount is ::"<<endl;
    int k = 60;
    cout << fractional_Knapsack(sack,k);
    return 0;
}
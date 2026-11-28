
/*

You are given an array of integers nums and an integer target, return indices of the two numbers such that they add up to target

You may assume that each input would have exactly one solution, and you may not use the same element twice.

You can return the answer in any order.

*/

#include<iostream>

using namespace std;

int main(){
    int n, target;
    cout<<"Number of Elements: ";
    cin>>n;
    int  *a= new int[n];
    for (int i=0; i<n; i++){
        cout<<"Element for index ["<<i<<"]: ";
        cin>>a[i];
    }

    cout<<"\n Enter the target number: ";
    cin>>target;

    for (int i=0; i<n; i++){
        for (int j=i; j<n; j++){
            if (a[i]+a[j]==target) cout<<"["<<i<<","<<j<<"]\t";
            else continue;
        }
        cout<<endl;
    }
    delete[] a;
    return 0;
}
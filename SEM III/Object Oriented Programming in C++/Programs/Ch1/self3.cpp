#include<iostream>
#include <climits>

using namespace std;

int main(){
    int n,max, min;
    cout<<"Size of array: ";
    cin>>n;

    int *a= new int[n];
    max=INT_MIN, min=INT_MAX;
    for (int i=0; i<n; i++){
        cout<<"Enter Element at index ["<<i<<"]: ";
        cin>>a[i];
        if (a[i]>max) max=a[i];
        if (a[i]<min) min=a[i];
    }
    cout<<endl<<"Largest is: "<<max<<" Smallest is: "<<min;
    delete[] a;
    return 0;
}
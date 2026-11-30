//Second large Number — Find the second distinct-large value.
#include <iostream>
#include <climits>

using namespace std;

int main(){
    int n, large=INT_MIN, slarge=INT_MIN;
    
    cout<<"Enter the size of Array: ";
    cin>>n;

    int *a=new int[n];

    for (int i=0; i<n; i++){
        cout<<"Element at index["<<i<<"]: ";
        cin>>a[i];
        if (a[i] > large) {
            slarge = large;
            large = a[i];
        }
        else if (a[i] < large && a[i] > slarge) slarge = a[i];
    
    }
    cout<<endl<<"Second largest Element is: "<<slarge<<endl<<endl;
    delete[] a;
    return 0;
}
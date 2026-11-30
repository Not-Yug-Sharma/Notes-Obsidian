#include<iostream>

using namespace std;

int main(){
    int n;
    cout<<"Enter Number of elements: ";
    cin>>n;

    int *a= new int[n], *b= new int[n];

    for (int i=0; i<n; i++){
        cout<<"Element at index ["<<i<<"]:";
        cin>>a[i];
    }
     for (int i=n-1; i>=0; i--){
        b[i]=a[n-1-i];
    }
    for (int i=0; i<n; i++){
        a[i]=b[i];
    }
    delete [] b;
    cout<<"Reversed array: "<<endl;

     for (int i=0; i<n; i++){
        cout<<a[i]<<endl;
    }
    delete[] a;
    return 0;
}
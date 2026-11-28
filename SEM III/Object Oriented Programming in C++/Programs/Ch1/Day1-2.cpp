#include<iostream>
using namespace std;

int main(){
    int a[3];

    for(int i=0; i<3; i++){
        cout<<"Enter Number "<<i+1<<": ";
        cin>>a[i];
    }

    int c = a[0];

    for(int i=1; i<3; i++){
        if(a[i] > c)
            c = a[i];
    }

    cout<<"The greatest of the three is "<<c;
    return 0;
}
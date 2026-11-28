#include<iostream>

using namespace std;

int main(){
    double n, a=1;
    cout<<"Enter a Number: ";
    cin>>n;

    while (n>=1)
    {
        a*=n;
        n--;
    }
    cout<<"factorial = "<<a;

    return 0;
}
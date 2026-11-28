#include<iostream>

using namespace std;

int main(){
    int a[10], neg=0, pos=0, even=0, odd=0;
    for (int i=0; i<=9;i++){
        cout<<"Enter Number "<<i+1<<": ";
        cin>>a[i];
        if (a[i]<0) neg++;
        else pos++;

        if (a[i]%2==0) even++;
        else odd++;
    }
    cout<<"Negative\tPositive\tEven\t\tOdd\n";
    cout<<neg<<"\t\t"<<pos<<"\t\t"<<even<<"\t\t"<<odd;
    return 0;
}
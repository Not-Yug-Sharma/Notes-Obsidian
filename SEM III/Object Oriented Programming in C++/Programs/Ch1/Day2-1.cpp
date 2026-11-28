#include<iostream>

using namespace std;

int main(){
    int a[3][4];

    for (int i=0; i<=2; i++){
       for (int j=0; j<=3;j++){
            cout<<"Enter Number ["<<i+1<<"]["<<j+1<<"]: ";
            cin>>a[i][j]; 
       }
       cout<<"\n";
    }

    cout<<"Numbers divisible by 3/5:\n";
    for(int i=0; i<=2; i++){
        for (int j=0; j<=3; j++){
            if (a[i][j]%3==0||a[i][j]%5==0) cout<<a[i][j]<<"\t";
            else cout<<"x\t";
        }
        cout<<"\n";
    }
    return 0;
}
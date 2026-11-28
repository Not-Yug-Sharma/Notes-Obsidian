#include<iostream>

using namespace std;

int main(){
    int a[3][4];

    for (int i=0; i<=2; i++){
        for (int j=0; j<=3; j++){
            cout<<"Enter Element ["<<i+1<<"]["<<j+1<<"]: ";
            cin>>a[i][j];

        }
        cout<<"\n";
    }

    cout<<"Normal Matrix::\n";
    for (int i=0; i<=2; i++){
        for (int j=0; j<=3; j++){
            cout<<a[i][j]<<"\t";        
        }
        cout<<"\n";
    }
    cout<<"Transpose Matrix::\n";
    for (int i=0; i<=3; i++){
        for (int j=0; j<=2; j++){
            cout<<a[j][i]<<"\t";        
        }
        cout<<"\n";
    }
}
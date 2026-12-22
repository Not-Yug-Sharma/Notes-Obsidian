#include<iostream>

using namespace std;

int main(){
    int n, flag=0;
    cout<<"Enter Array size: ";
    cin>>n;
    int *a=new int[n];

    for (int i=0; i<n; i++){
        cout<<"ENter element at index ["<<i<<"]: ";
        cin>>a[i];
    }

    for (int i=0; i<n; i++){
        for(int j=i+1; j<n; j++){
            if (a[i]==a[j]){ flag++; break;}
        }
        if(flag>0) break;
    }
    cout<<endl<<(flag>0?"true":"false");
    delete[] a;
    return 0;
}

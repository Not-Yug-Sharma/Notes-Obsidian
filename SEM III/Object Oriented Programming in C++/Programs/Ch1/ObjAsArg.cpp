#include<iostream>

using namespace std;

class Distance{
    int ft=0, in=0;

    public:
        void setDistance(int f, int i){
            ft=f;
            in=i;
        }
        void showDistance(){
            cout<<endl<<"Distance: "<<ft<<"'"<<in<<"''"<<endl;
        }

        void addDistance(Distance d1, Distance d2){
            in=in+d1.in+d2.in;
            if(in>11){
                ft=ft+(in/12);
                in=in%12;
            }
            ft=ft+d1.ft+d2.ft;
        }
};

int main(){
    int  f, i;

    Distance d[2], d3;
    for(int a=0; a<2; a++){
        cout<<"Distance in feet,inch format for : ";
        cin>>f>>i;

        d[a].setDistance(f,i);

    }

    d3.addDistance(d[0],d[1]);

    for(int a=0; a<2; a++) d[a].showDistance();

    d3.showDistance();

    return 0;
}

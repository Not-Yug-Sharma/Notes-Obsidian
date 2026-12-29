#include<iostream>
#include<iomanip>
#include<random>
#include<string>


using namespace std;

class Account{
    long int account_number=0;
    string address;
    double balance=0;
    //static long int a[10000];
    void setAccnNumber(){
        
        random_device rd;
        mt19937 gen(rd());

        uniform_int_distribution<long int> dist(1000000, 1999999);

        account_number = dist(gen);
    }

    public:
        string name;
        void create_account(){
            cout<<endl<<"Enter Your name: ";
            getline(cin>>ws,name);
            cout<<endl<<"Enter Your Address: ";
            getline(cin, address);
            setAccnNumber();
            cout<<"Your Account Number is: "<<account_number;
        }
        void balance_check(){
            cout<<endl<<"Current Balance is: "<<fixed<<setprecision(2)<<balance;
        }
        void check_account(){
            if(account_number==0){
                cout<<endl<<"No account detected!"<<endl;
            }
            else{
                cout<<endl<<"Name: "<<name;
                cout<<"\t\tAddress: "<<address;
                cout<<endl<<"Account Number: "<<account_number;
                cout<<"\t\tYour Balance is: "<<fixed<<setprecision(2)<<balance<<endl;
            }
        }

        void action(int n){
            double amt;
            balance_check();
            cout<<endl<<"Amount : ";
            cin>>amt;
            if (n==1){
                balance+=amt;
                cout<<fixed<<setprecision(2)<<amt<<" has been sucessfully deposited";
                balance_check();
            }
            else if(n==2){
                if(balance<=0||balance<amt) cout<<endl<<"Unable to perform Transaction";
                else {
                    balance-=amt; 
                    cout<<endl<<fixed<<setprecision(2)<<amt<<" has been sucessfully withdrawn.";
                    balance_check();
            }
        }
    }
};
void menu_selector(int a, Account &acc){
        switch (a)
        {
            case 1:
                acc.create_account();
            case 2:
                acc.check_account();
                break;

            case 3:
                acc.action(1);
                break;

            case 4:
                acc.action(2);
                break;
            
            default:
                cout<<endl<<"INVALID OPTION!"<<endl;
                break;
        }

}

int main(){
    int choice;
    Account acc;
    while(true) {
        cout << "\n" << setfill('-') << setw(50) << "-" << setfill(' ');
        cout << "\n" << left << setw(28) << "1. Create Account"
             << "2. Check Account";
        cout << "\n" << left << setw(28) << "3. Deposit"
             << "4. Withdraw";

        cout << "\n5. Exit";
        cout << "\n" << setfill('-') << setw(50) << "-" << setfill(' ');
        cout << "\n\nYour Choice: ";
        cin >> choice;
        if(choice == 5)
            break;

        menu_selector(choice, acc);
    }

    return 0;
}




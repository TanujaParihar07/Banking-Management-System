#include<iostream>
#include<vector>
using namespace std;
class BankAccount{
    private:
    string name;
    int accountNum;
    double balance;
    public:
    BankAccount(string n,int ac,double bal){
        name=n;
        accountNum = ac;
        balance = bal;
    }
    string getName(){
        return name;
    }
    int getAccountNum(){
        return accountNum;
    }
    double getBalance(){
        return balance;
    }
    void deposite(double amount){
        balance = balance+amount;
    }
    void withdraw(double amount ){
        if(balance >= amount){
            balance=balance - amount;
            cout<<"\t\tWithdraw Successfully...."<<endl;

        }
        else{
            cout<<"\t\tInsufficient Balance......"<<endl;
        }
        

    }


};
class BankManagement {
    private:
    vector<BankAccount> accounts;
    public :
    void AddAccount(string name, int accountNum, double balance)
    {
        accounts.push_back(BankAccount(name,accountNum,balance));
    }
    void showAllAccounts(){
        cout<<"\t\tAll Account Holders"<<endl;
        for(int i=0;i<accounts.size();i++){
            cout<<"Name :"<<accounts[i].getName()<<" \nAccount Number :"<<accounts[i].getAccountNum()<<"\nBalance :"<<accounts[i].getBalance()<<endl;

        }
    }
    void searchAccount(int account){
        cout<<"\t\tAccount Holder"<<endl;
        for(int i=0;i<accounts.size();i++){
            if(accounts[i].getAccountNum()==account){
                cout<<"Name :"<<accounts[i].getName()<<"\nAccount Number :"<<accounts[i].getAccountNum()<<"\nBalance :"<<accounts[i].getBalance()<<endl;
            }
        }
    }
    BankAccount*findAccount(int accountNum){
        for(int i= 0;i<accounts.size();i++){
            if(accounts[i].getAccountNum()==accountNum){
                return &accounts[i];
            }
        }
        return nullptr;
    }

};
int main()
{
    BankManagement bank;
    int choice;
    char op;
    do{
        system("cls");
        cout<<"\t\t**************************"<<endl;
        cout<<"\t\t::BANK MANAGEMENT SYSTEM::"<<endl;
        cout<<"\t\t**************************"<<endl;
        cout<<"\t\t\tMain Menu"<<endl;
        cout<<"\t\t---------------------------"<<endl;
        cout<<"\t\t 1. Create New Account"<<endl;
        cout<<"\t\t 2. Show All Account"<<endl;
        cout<<"\t\t 3. Search Account"<<endl;
        cout<<"\t\t 4. Deposite Money"<<endl;
        cout<<"\t\t 5. Withdraw Money"<<endl;
        cout<<"\t\t 6. Exit"<<endl;
        cout<<"\t\t---------------------------"<<endl;
        cout<<"\t\t Enter Your Choice :";
        cin>>choice;
        switch(choice){
            case 1 :{
                string name;
                int accountNum;
                double balance;
                cout<<"\t\tEnter Name :";
                cin>>name;
                cout<<"\t\t Enter Account Number :";
                cin>>accountNum;
                cout<<"\t\tEnter Initial Balance :";
                cin>>balance;
                bank.AddAccount(name,accountNum,balance);
                cout<<"\t\tAccount Created Successfully......."<<endl;
                break;

            }
            case 2: {
                bank.showAllAccounts();
                break;
            }
            case 3: {
                int accountNum;
                cout<<"Enter Account Number :";
                cin>>accountNum;
                bank.searchAccount(accountNum);
                break;
            }
            case 4:{
                int accountNum;
                double amount;
                cout<<"\t\tEnter Account to Deposite Money :";
                cin>>accountNum;
                BankAccount*account=bank.findAccount(accountNum);
                if(account!=NULL){
                    cout<<"\t\tEnter Account to Deposite :";
                    cin>>amount;
                    account->deposite(amount);
                    cout<<"\t\t"<<amount<<"Deposite Successfully......"<<endl;


                }
                else{
                    cout<<"\t\tAccount Not Found...."<<endl;
                    cin>>op;
                }
                break;
            }
            case 5 :{
                int accountNum;
                double amount;
                cout<<"\t\tEnter Account to Withdraw Money :";
                cin>>accountNum;
                BankAccount*account=bank.findAccount(accountNum);
                if(account!=NULL){
                    cout<<"\t\tEnter Account to withdraw :";
                    cin>>amount;
                    account->withdraw(amount);
                }
                else{
                    cout<<"\t\tAccount Not Found...."<<endl;
                    cin>>op;
                }

                break;
            }
            case 6 :{
                exit(1);
                break;
            }
        }
        cout<<"\t\t Do You Want to Continue or Exit [Yes/No] ?? ";
        cin>>op;

    }
    while(op == 'y'||op =='Y');
    
}
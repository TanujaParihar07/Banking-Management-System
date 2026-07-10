#include <iostream>
#include <vector>
#include <sstream> 
using namespace std;

class BankAccount {
private:
    string name;
    int accountNum;
    double balance;
    vector<string> transactionHistory;

public:
    BankAccount(string n, int ac, double bal) {
        name = n;
        accountNum = ac;
        balance = bal;

        stringstream ss;
        ss << "Account opened with initial balance: " << balance;
        transactionHistory.push_back(ss.str());
    }

    string getName() {
        return name;
    }

    int getAccountNum() {
        return accountNum;
    }

    double getBalance() {
        return balance;
    }

    void addTransaction(const string& transaction) {
        transactionHistory.push_back(transaction);
    }

    void deposit(double amount) {
        balance += amount;
        stringstream ss;
        ss << "Deposited: " << amount << ", New Balance: " << balance;
        addTransaction(ss.str());
    }

    void withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            stringstream ss;
            ss << "Withdrawn: " << amount << ", New Balance: " << balance;
            addTransaction(ss.str());
            cout << "\t\tWithdraw Successfully...." << endl;
        } else {
            cout << "\t\tInsufficient Balance......" << endl;
        }
    }

    void showTransactions() {
        cout << "\t\tTransaction History for Account " << accountNum << ":\n";
        if (transactionHistory.empty()) {
            cout << "\t\tNo transactions found.\n";
        } else {
            for (const string& t : transactionHistory) {
                cout << "\t\t" << t << endl;
            }
        }
    }
};

class BankManagement {
private:
    vector<BankAccount> accounts;
    static int nextAccountNumber;

public:
    void AddAccount(string name, double balance) {
        int generatedNum = nextAccountNumber++;
        accounts.push_back(BankAccount(name, generatedNum, balance));
        cout << "\t\tAccount Created Successfully with Account Number: " << generatedNum << endl;
    }

    void showAllAccounts() {
        cout << "\t\tAll Account Holders" << endl;
        for (int i = 0; i < accounts.size(); i++) {
            cout << "Name: " << accounts[i].getName()
                 << "\nAccount Number: " << accounts[i].getAccountNum()
                 << "\nBalance: " << accounts[i].getBalance() << "\n" << endl;
        }
    }

    void searchAccount(int account) {
        cout << "\t\tAccount Holder" << endl;
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNum() == account) {
                cout << "Name: " << accounts[i].getName()
                     << "\nAccount Number: " << accounts[i].getAccountNum()
                     << "\nBalance: " << accounts[i].getBalance() << endl;
                return;
            }
        }
        cout << "\t\tAccount Not Found..." << endl;
    }

    BankAccount* findAccount(int accountNum) {
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNum() == accountNum) {
                return &accounts[i];
            }
        }
        return nullptr;
    }
};

int BankManagement::nextAccountNumber = 1001;

int main() {
    BankManagement bank;
    int choice;
    char op;

    do {
        system("cls"); 
        cout << "\t\t::BANK MANAGEMENT SYSTEM::" << endl;
        cout << "\t\t\tMain Menu" << endl;
        cout << "\t\t---------------------------" << endl;
        cout << "\t\t 1. Create New Account" << endl;
        cout << "\t\t 2. Show All Account" << endl;
        cout << "\t\t 3. Search Account" << endl;
        cout << "\t\t 4. Deposit Money" << endl;
        cout << "\t\t 5. Withdraw Money" << endl;
        cout << "\t\t 6. View Transaction History" << endl;
        cout << "\t\t 7. Exit" << endl;
        cout << "\t\t---------------------------" << endl;
        cout << "\t\t Enter Your Choice : ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string name;
                double balance;
                cout << "\t\tEnter Name : ";
                cin >> name;
                cout << "\t\tEnter Initial Balance : ";
                cin >> balance;
                bank.AddAccount(name, balance);
                break;
            }
            case 2: {
                bank.showAllAccounts();
                break;
            }
            case 3: {
                int accountNum;
                cout << "Enter Account Number : ";
                cin >> accountNum;
                bank.searchAccount(accountNum);
                break;
            }
            case 4: {
                int accountNum;
                double amount;
                cout << "\t\tEnter Account to Deposit Money : ";
                cin >> accountNum;
                BankAccount* account = bank.findAccount(accountNum);
                if (account != NULL) {
                    cout << "\t\tEnter Amount to Deposit : ";
                    cin >> amount;
                    account->deposit(amount);
                    cout << "\t\t" << amount << " Deposited Successfully......" << endl;
                } else {
                    cout << "\t\tAccount Not Found...." << endl;
                }
                break;
            }
            case 5: {
                int accountNum;
                double amount;
                cout << "\t\tEnter Account to Withdraw Money : ";
                cin >> accountNum;
                BankAccount* account = bank.findAccount(accountNum);
                if (account != NULL) {
                    cout << "\t\tEnter Amount to Withdraw : ";
                    cin >> amount;
                    account->withdraw(amount);
                } else {
                    cout << "\t\tAccount Not Found...." << endl;
                }
                break;
            }
            case 6: {
                int accountNum;
                cout << "\t\tEnter Account Number to View Transaction History : ";
                cin >> accountNum;
                BankAccount* account = bank.findAccount(accountNum);
                if (account != NULL) {
                    account->showTransactions();
                } else {
                    cout << "\t\tAccount Not Found...." << endl;
                }
                break;
            }
            case 7: {
                exit(0);
            }
            default:
                cout << "\t\tInvalid Choice! Please try again." << endl;
        }

        cout << "\n\t\tDo You Want to Continue? [Y/N]: ";
        cin >> op;

    } while (op == 'y' || op == 'Y');

    return 0;
} 
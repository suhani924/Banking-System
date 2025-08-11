#include <iostream>
#include <string>

using namespace std;

class BankAccount {
protected:
    int accountNumber;
    string accountHolder;
    double balance;

public:
    BankAccount(int accNo, string name, double bal) {
        accountNumber = accNo;
        accountHolder = name;
        balance = 0;
        deposit(bal);
    }

    virtual void deposit(double amount) {
        balance += amount;
        cout << "Deposited $" << amount << " successfully" << endl;
    }

    virtual bool withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            cout << "Withdrew $" << amount << " successfully" << endl;
            return true;
        } else {
            cout << "Insufficient Balance." << endl;
            return false;
        }
    }

    virtual void display() = 0;
    virtual void calculateInterest() {}
    virtual void displayBalance() {
        cout << "Current Balance $" << balance << " successfully." << endl;
    }

    int getAccountNumber() { return accountNumber; }

    virtual ~BankAccount() {}
};

class SavingsAccount : public BankAccount {
    double interestRate;

public:
    SavingsAccount(int accNo, string name, double bal, double rate)
        : BankAccount(accNo, name, bal), interestRate(rate) {
        cout << "Savings Account created successfully." << endl;
    }

    void calculateInterest()  {
        double interest = balance * interestRate / 100;
        balance += interest;
        cout << "Interest $" << interest << " added." << endl;
    }

    void display()  {
        cout << endl << "--- Savings Account ---" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolder  << endl;
        cout << "Current Balance: $" << balance << endl;
        cout << "Interest Rate: " << interestRate << "%" << endl;
    }
};

class CheckingAccount : public BankAccount {
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string name, double bal, double overdraft)
        : BankAccount(accNo, name, bal), overdraftLimit(overdraft) {
        cout << "Checking Account created successfully." << endl;
    }

    bool withdraw(double amount) override {
        if (balance >= amount) {
            balance -= amount;
            cout << "Withdrew $" << amount << " successfully." << endl;
            return true;
        } else if ((balance + overdraftLimit) >= amount) {
            double overdraftUsed = amount - balance;
            balance = 0;
            cout << "Withdrew $" << (amount - overdraftUsed) << " successfully." << endl;
            cout << "Overdraft used: $" << overdraftUsed << endl;
            return true;
        } else {
            cout << "Withdrawal exceeds overdraft limit" << endl;
            return false;
        }
    }

    void display()  {
        cout << endl << "--- Checking Account ---" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolder << endl;
        cout << "Current Balance: $" << balance << endl;
        cout << "Overdraft Limit: $" << overdraftLimit << endl;
    }
};

class FixedDepositAccount : public BankAccount {
    int termMonths;

public:
    FixedDepositAccount(int accNo, string name, double bal, int term)
        : BankAccount(accNo, name, bal), termMonths(term) {
        cout << "Fixed Deposit Account created successfully" << endl;
    }

    void display() {
        cout << endl << "--- Fixed Deposit Account ---" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolder << endl;
        cout << "Current Balance: $" << balance << endl;
        cout << "Term Duration: " << termMonths << " months" << endl;
    }
};

int main() {
    const int MAX_ACCOUNTS = 10;
    BankAccount* accounts[MAX_ACCOUNTS];
    int accountCount = 0;
    int choice;

    do
    {
      cout << endl << "=== BANKING SYSTEM MENU ===" << endl;
        cout << "1. Create Savings Account" << endl;
        cout << "2. Create Checking Account" << endl;
        cout << "3. Create Fixed Deposit Account" << endl;
        cout << "4. Deposit" << endl;
        cout << "5. Withdraw" << endl;
        cout << "6. Display All Accounts" << endl;
        cout << "7. Calculate Interest" << endl;
        cout << "8. Display Balance" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

    switch (choice) {
    case 1: {
        int accNo;
        string name;
        double bal, rate;
        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> bal;
        cout << "Enter Interest Rate (%): ";
        cin >> rate;
        accounts[accountCount++] = new SavingsAccount(accNo, name, bal, rate);
        break;
    }

    case 2: {
        int accNo;
        string name;
        double bal, limit;
        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> bal;
        cout << "Enter Overdraft Limit: ";
        cin >> limit;
        accounts[accountCount++] = new CheckingAccount(accNo, name, bal, limit);
        break;
    }

    case 3: {
        int accNo, term;
        string name;
        double bal;
        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> bal;
        cout << "Enter Term Duration (months): ";
        cin >> term;
        accounts[accountCount++] = new FixedDepositAccount(accNo, name, bal, term);
        break;
    }

    case 4: {
        int accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Amount to Deposit: ";
        cin >> amount;
        bool found = false;
        for (int i = 0; i < accountCount; i++) {
            if (accounts[i]->getAccountNumber() == accNo) {
                accounts[i]->deposit(amount);
                accounts[i]->displayBalance();
                found = true;
                break;
            }
        }
        break;
    }

    case 5: {
        int accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Amount to Withdraw: ";
        cin >> amount;
        bool found = false;
        for (int i = 0; i < accountCount; i++) {
            if (accounts[i]->getAccountNumber() == accNo) {
                accounts[i]->withdraw(amount);
                accounts[i]->displayBalance();
                found = true;
                break;
            }
        }
        break;
    }

    case 6: {
        for (int i = 0; i < accountCount; i++) {
            cout << endl << "--- Account [" << i << "] ---" << endl;
            accounts[i]->display();
        }
        break;
    }

    case 7: {
        for (int i = 0; i < accountCount; i++) {
            accounts[i]->calculateInterest();
        }
        break;
    }

    case 8: {
        for (int i = 0; i < accountCount; i++) {
            cout << endl << "--- Account [" << i << "] ---" << endl;
            accounts[i]->displayBalance();
        }
        break;
    }

    case 9:
        cout << "Thank you, visit again!" << endl;
        break;

    default:
        cout << "Invalid choice" << endl;
        break;
    }
    } while (choice != 9);
    

    return 0;
}
// Banking system project Compelete 
#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>
using namespace std;

// Abstract base class
class Account {
protected:
    string owner;
    double balance;

public:
    Account(string name, double bal) : owner(name), balance(bal) {
        if (bal < 0) throw invalid_argument("Initial balance cannot be negative.");
    }

    virtual ~Account() {}

    // Pure virtual methods
    virtual void showDetails() const = 0;
    virtual void deposit(double amount) = 0;
    virtual bool withdraw(double amount) = 0;
    
    double getBalance() const { return balance; }
    string getOwner() const { return owner; }
};

// Derived class - SavingsAccount
class SavingsAccount : public Account {
private:
    double interestRate;

public:
    SavingsAccount(string name, double bal, double rate)
        : Account(name, bal), interestRate(rate) {}

    void showDetails() const override {
        cout << "[Savings] Owner: " << owner
             << ", Balance: " << balance
             << ", Interest Rate: " << interestRate << "%" << endl;
    }

    void deposit(double amount) override {
        if (amount <= 0) throw invalid_argument("Deposit amount must be positive.");
        balance += amount;
    }

    bool withdraw(double amount) override {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }
};

// Derived class - CheckingAccount
class CheckingAccount : public Account {
private:
    double overdraftLimit;

public:
    CheckingAccount(string name, double bal, double limit)
        : Account(name, bal), overdraftLimit(limit) {}

    void showDetails() const override {
        cout << "[Checking] Owner: " << owner
             << ", Balance: " << balance
             << ", Overdraft Limit: " << overdraftLimit << endl;
    }

    void deposit(double amount) override {
        if (amount <= 0) throw invalid_argument("Deposit amount must be positive.");
        balance += amount;
    }

    bool withdraw(double amount) override {
        if (amount <= 0 || (balance - amount < -overdraftLimit)) return false;
        balance -= amount;
        return true;
    }
};

class Bank {
private:
    vector<unique_ptr<Account>> accounts;
    static int totalAccounts;

public:
    void addAccount(unique_ptr<Account> acc) {
        accounts.push_back(move(acc));
        totalAccounts++;
    }

    void showAllAccounts() const {
        for (const auto& acc : accounts) {
            acc->showDetails();
        }
        cout << "Total Accounts: " << totalAccounts << endl;
    }

    static int getTotalAccounts() {
        return totalAccounts;
    }
};

int Bank::totalAccounts = 0;

int main() {
    try {
        Bank bank;

        bank.addAccount(make_unique<SavingsAccount>("Shivam", 5000, 2.5));
        bank.addAccount(make_unique<CheckingAccount>("Rohit", 7000, 1000));
    bank.addAccount(make_unique<CheckingAccount>("Rohit", 7000, 1000));
        bank.showAllAccounts();

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}

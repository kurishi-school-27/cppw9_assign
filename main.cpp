#include <iostream>
#include <iomanip>
using namespace std;

class bankAccount {
protected:
    int accountNumber;
    double balance;

public:
    bankAccount() {
        accountNumber = 0;
        balance = 0.0;
    }

    bankAccount(int accNum, double bal) {
        accountNumber = accNum;
        balance = bal;
    }

    void setAccountNumber(int accNum) {
        accountNumber = accNum;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }

    void deposit(double amount) {
        balance += amount;
    }

    virtual void withdraw(double amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "Insufficient funds.\n";
    }

    virtual void print() const {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: $" << fixed << setprecision(2)
             << balance << endl;
    }
};

// Checking Account Class
class checkingAccount : public bankAccount {
private:
    double interestRate;
    double minimumBalance;
    double serviceCharges;

public:
    checkingAccount()
        : bankAccount() {
        interestRate = 0;
        minimumBalance = 0;
        serviceCharges = 0;
    }

    checkingAccount(
        int accNum,
        double bal,
        double rate,
        double minBal,
        double charges)
        : bankAccount(accNum, bal) {

        interestRate = rate;
        minimumBalance = minBal;
        serviceCharges = charges;
    }

    void setInterestRate(double rate) {
        interestRate = rate;
    }

    double getInterestRate() const {
        return interestRate;
    }

    void setMinimumBalance(double minBal) {
        minimumBalance = minBal;
    }

    double getMinimumBalance() const {
        return minimumBalance;
    }

    void setServiceCharges(double charges) {
        serviceCharges = charges;
    }

    double getServiceCharges() const {
        return serviceCharges;
    }

    void postInterest() {
        balance += balance * interestRate;
    }

    bool belowMinimum() const {
        return balance < minimumBalance;
    }

    void writeCheck(double amount) {
        withdraw(amount);
    }

    void withdraw(double amount) override {
        if (amount <= balance) {
            balance -= amount;

            if (balance < minimumBalance) {
                balance -= serviceCharges;
                cout << "Service charge applied: $"
                     << serviceCharges << endl;
            }
        }
        else {
            cout << "Insufficient funds.\n";
        }
    }

    void print() const override {
        cout << "\n--- Checking Account ---\n";
        bankAccount::print();

        cout << "Interest Rate: "
             << interestRate * 100 << "%\n";

        cout << "Minimum Balance: $"
             << minimumBalance << endl;

        cout << "Service Charges: $"
             << serviceCharges << endl;
    }
};

class savingsAccount : public bankAccount {
private:
    double interestRate;

public:
    savingsAccount()
        : bankAccount() {
        interestRate = 0;
    }

    savingsAccount(
        int accNum,
        double bal,
        double rate)
        : bankAccount(accNum, bal) {

        interestRate = rate;
    }

    void setInterestRate(double rate) {
        interestRate = rate;
    }

    double getInterestRate() const {
        return interestRate;
    }

    void postInterest() {
        balance += balance * interestRate;
    }

    void withdraw(double amount) override {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "Insufficient funds.\n";
    }

    void print() const override {
        cout << "\n--- Savings Account ---\n";
        bankAccount::print();

        cout << "Interest Rate: "
             << interestRate * 100
             << "%\n";
    }
};

int main() {

    checkingAccount checkAcc(
        1001,
        1500,
        0.03,
        1000,
        25);

    savingsAccount saveAcc(
        2001,
        3000,
        0.05);

    checkAcc.deposit(500);

    checkAcc.writeCheck(1200);

    checkAcc.postInterest();

    checkAcc.print();

    saveAcc.deposit(1000);

    saveAcc.withdraw(500);

    saveAcc.postInterest();

    saveAcc.print();

    return 0;
}

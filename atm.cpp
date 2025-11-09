#include <iostream>
#include <vector>
#include <string>
using namespace std;

class ATM {
private:
    double balance;
    int pin;
    vector<string> miniStatement; // stores recent transactions

public:
    // Constructor to initialize account
    ATM(double bal, int p) {
        balance = bal;
        pin = p;
    }

    // Verify PIN
    bool verifyPin(int enteredPin) {
        return pin == enteredPin;
    }

    // Check balance
    void checkBalance() {
        cout << "Your current balance is: ₹" << balance << endl;
    }

    // Deposit money
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            miniStatement.push_back("Deposited: ₹" + to_string((int)amount));
            cout << "Successfully deposited ₹" << amount << endl;
        } else {
            cout << "Invalid deposit amount!" << endl;
        }
    }

    // Withdraw money
    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            miniStatement.push_back("Withdrew: ₹" + to_string((int)amount));
            cout << "Successfully withdrew ₹" << amount << endl;
        } else if (amount > balance) {
            cout << "Insufficient balance!" << endl;
        } else {
            cout << "Invalid withdrawal amount!" << endl;
        }
    }

    // Show mini statement
    void showMiniStatement() {
        cout << "\n------ Mini Statement ------\n";
        if (miniStatement.empty()) {
            cout << "No transactions yet.\n";
        } else {
            for (string t : miniStatement) {
                cout << t << endl;
            }
        }
        cout << "-----------------------------\n\n";
    }
};

int main() {
    double initialBalance = 10000.0;
    int setPin = 1234;
    ATM user(initialBalance, setPin);

    cout << "********** WELCOME TO C++ ATM **********" << endl;
    cout << "Enter your PIN: ";
    int enteredPin;
    cin >> enteredPin;

    if (!user.verifyPin(enteredPin)) {
        cout << "Incorrect PIN! Exiting..." << endl;
        return 0;
    }

    int choice;
    do {
        cout << "\n========== ATM MENU ==========\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. View Mini Statement\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            user.checkBalance();
            break;
        case 2: {
            double amount;
            cout << "Enter amount to deposit: ₹";
            cin >> amount;
            user.deposit(amount);
            break;
        }
        case 3: {
            double amount;
            cout << "Enter amount to withdraw: ₹";
            cin >> amount;
            user.withdraw(amount);
            break;
        }
        case 4:
            user.showMiniStatement();
            break;
        case 5:
            cout << "Thank you for using C++ ATM!" << endl;
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}

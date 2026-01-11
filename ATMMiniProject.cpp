#include <iostream>
using namespace std;

void clearScreen() {
    cout << "\033[H\033[2J" << flush;
}

void showMenu() {
    cout << "********** Menu **********" << endl;
    cout << "1. Check Balance" << endl;
    cout << "2. Deposit" << endl;
    cout << "3. Withdrawal" << endl;
    cout << "4. Change PIN" << endl;
    cout << "5. Exit" << endl;
    cout << "**************************" << endl;
}

int main() {
    int option, pin = 1234, enteredPin, dailyWithdrawal = 0;
    double balance = 1000, withdrawAmount;
    string lastTransaction1 = "", lastTransaction2 = "", lastTransaction3 = "";

    int attempts = 3;
    do {
        cout << "Enter PIN: ";
        cin >> enteredPin;
        if (enteredPin == pin) break;
        attempts--;
        cout << "Incorrect PIN! Attempts left: " << attempts << endl;
    } while (attempts > 0);

    if (attempts == 0) {
        cout << "Too many incorrect attempts. Exiting..." << endl;
        return 0;
    }

    do {
        clearScreen();
        showMenu();
        cout << "Option: ";
        cin >> option;

        switch (option) {
            case 1:
                cout << "Your balance is " << balance << " Rial" << endl;
                if (balance < 100) cout << " Warning: Low Balance!" << endl;
                break;

            case 2: {
                cout << "Deposit Amount: ";
                double depositAmount;
                cin >> depositAmount;
                if (depositAmount > 0) {
                    balance += depositAmount;
                    lastTransaction3 = lastTransaction2;
                    lastTransaction2 = lastTransaction1;
                    lastTransaction1 = "Deposited: " + to_string(depositAmount) + " Rial";
                    cout << "New Balance: " << balance << " Rial" << endl;
                } else {
                    cout << "Invalid deposit amount!" << endl;
                }
                break;
            }

            case 3:
                cout << "Withdrawal Amount: ";
                cin >> withdrawAmount;

                if (withdrawAmount <= balance && withdrawAmount > 0) {
                    if (dailyWithdrawal + withdrawAmount > 5000) {
                        cout << "The withdrawal exceeds the daily limit!" << endl;
                    } else {
                        double fee = withdrawAmount * 0.01;
                        balance -= (withdrawAmount + fee);
                        dailyWithdrawal += withdrawAmount;
                        lastTransaction3 = lastTransaction2;
                        lastTransaction2 = lastTransaction1;
                        lastTransaction1 = "Withdrew: " + to_string(withdrawAmount) + " Rial (-1% fee)";
                        cout << "New Balance: " << balance << " Rial" << endl;
                    }
                } else {
                    cout << "Insufficient funds or invalid amount!" << endl;
                }
                break;

            case 4:
                cout << "Enter new PIN: ";
                cin >> pin;
                cout << "PIN changed successfully!" << endl;
                break;

            case 5:
                cout << "Bye, Have a nice day!" << endl;
                break;

            default:
                cout << "Invalid option! Try again." << endl;
        }

        cout << "\nRecent Transactions:" << endl;
        if (!lastTransaction1.empty()) cout << "- " << lastTransaction1 << endl;
        if (!lastTransaction2.empty()) cout << "- " << lastTransaction2 << endl;
        if (!lastTransaction3.empty()) cout << "- " << lastTransaction3 << endl;

        if (option != 5) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    } while (option != 5);

    return 0;
}

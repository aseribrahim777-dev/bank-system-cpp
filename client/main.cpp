#include <iostream>
#include <string>
#include <limits>
#include "SendRequests.h"
#include "LoginClass.h"
#include "RegisterClass.h"

using namespace std;

// Reads an integer; returns false (and clears the stream) on bad input.
static bool readInt(int& out) {
    if (cin >> out) return true;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

int main() {
    
    string user_name, password;
    SendRequests req;
    int choice;

    cout << "============= Welcome to AAHO Bank System ====================" << endl;
    cout << "1. Login" << endl;
    cout << "2. Register" << endl;

    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        cout << "\n========== Login ==========\n";

        L_C login;

        cout << "User name: ";
        cin >> user_name;

        cout << "Password: ";
        cin >> password;

        if (req.SendLoginAuthRequest(user_name, password)) {
            cout << "Login successful! Welcome, " << user_name << "!" << endl;

            while (true) {
                cout << "\n1. Deposit" << endl;
                cout << "2. Withdraw" << endl;
                cout << "3. Transfer" << endl;
                cout << "4. Balance" << endl;
                cout << "5. Transactions" << endl;
                cout << "6. Pay utility bill" << endl;
                cout << "0. Exit" << endl;

                cout << "Enter choice: ";
                if (!readInt(choice)) {
                    cout << "Invalid choice\n";
                    continue;
                }

                if (choice == 0) {
                    break;
                }
                else if (choice == 1) {
                    int amount;
                    cout << "Enter the amount you want to deposit: ";
                    if (!readInt(amount)) { cout << "Invalid amount\n"; continue; }
                    cout << (req.sendDeposit(amount) ? "Deposit is done successfully!" : "Deposit failed (check the amount or the server).") << "\n";
                }
                else if (choice == 2) {
                    int amount;
                    cout << "Enter the amount you want to withdraw: ";
                    if (!readInt(amount)) { cout << "Invalid amount\n"; continue; }
                    cout << (req.sendWithDraw(amount) ? "Withdraw is done successfully!" : "Withdraw failed (not enough balance or invalid amount).") << "\n";
                }
                else if (choice == 3) {
                    int amount;
                    string receiver_username;
                    cout << "Enter the receiver username: ";
                    cin >> receiver_username;
                    cout << "Enter the amount you want to transfer: ";
                    if (!readInt(amount)) { cout << "Invalid amount\n"; continue; }
                    if (req.sendTransfer(receiver_username, amount)) {
                        cout << "Transfer is done successfully!\n";
                    }
                    else {
                        cout << "Receiver username is invalid or you don't have enough balance\n";
                    }
                }
                else if (choice == 4) {
                    int balance = req.sendGetBalance();
                    if (balance < 0) cout << "Could not get the balance.\n";
                    else cout << "Your balance is: " << balance << "\n";
                }
                else if (choice == 5) {
                    cout << req.sendGetTransactions() << endl;
                }
                else if (choice == 6) {
                    string utility;
                    int price;
                    cout << "Utility name: ";
                    cin >> utility;
                    cout << "Price: ";
                    if (!readInt(price)) { cout << "Invalid price\n"; continue; }
                    cout << (req.sendUtilitiesReq(utility, price) ? "Bill paid.\n" : "Payment failed (not enough balance or invalid price).\n");
                }
                else {
                    cout << "Invalid choice\n";
                }
            }
        }
        else {
            cout << "Invalid Username or Password\n";
        }
    }

    else if (choice == 2) {
        cout << "\n========== Register ==========\n";

        R_C reg;
        string firstName, lastName, email, address, dob;
        string national_id, phone;

        cout << "Username: ";
        cin >> user_name;
        cout << reg.setUserName(user_name) << endl;

        cout << "Password: ";
        cin >> password;
        cout << reg.setPassword(password) << endl;

        cout << "First Name: ";
        cin >> firstName;
        cout << reg.setFirstName(firstName) << endl;

        cout << "Last Name: ";
        cin >> lastName;
        cout << reg.setLastName(lastName) << endl;

        cout << "Email: ";
        cin >> email;
        cout << reg.setEmail(email) << endl;

        cout << "National ID (14 digits): ";
        cin >> national_id;
        if (!reg.setNationalId(national_id)) {
            cout << "Registration failed.\n";
            return 0;
        }

        cout << "Phone Number (11 digits): ";
        cin >> phone;
        if (!reg.setPhoneNumber(phone)) {
            cout << "Registration failed.\n";
            return 0;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Address: ";
        getline(cin, address);
        cout << reg.setAddress(address) << endl;

        cout << "Date of Birth: ";
        getline(cin, dob);
        cout << reg.setDateOfBirth(dob) << endl;

        if (req.SendRegisterRequest(user_name, email, password, firstName, lastName, national_id, phone, address, dob))
            cout << "You registered successfully!" << endl;
        else
            cout << "Registration failed (username may be taken, or the server is unreachable)." << endl;
    }


    else {
        cout << "Invalid choice.\n";
    }

    return 0;
    
    
}

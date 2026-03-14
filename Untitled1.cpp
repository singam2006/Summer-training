#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdio>
#include <ctime>
#include <cstring>
#include <limits>
using namespace std;

const float MIN_BALANCE = 1000.0f;


void logTransaction(int accNo, const string& type, float amount, int targetAcc = 0) {
    ofstream log("transactions.txt", ios::app);
    time_t now = time(0);
    char* dt = ctime(&now);
    dt[strlen(dt) - 1] = '\0';

    if (type == "TRANSFER")
        log << dt << " | " << type << " | From: " << accNo
            << " To: " << targetAcc << " | Amount: Rs. " << amount << endl;
    else
        log << dt << " | " << type << " | Account: "
            << accNo << " | Amount: Rs. " << amount << endl;

    log.close();
}
class Account {
public:
    char bankName[50];
    char branch[50];
    int accNo;
    char name[50];
    float balance;

    void create() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Bank Name: ";
        cin.getline(bankName, 50);

        cout << "Enter Branch Name: ";
        cin.getline(branch, 50);

        cout << "Enter Account Number: ";
        cin >> accNo;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Account Holder Name: ";
        cin.getline(name, 50);

        cout << "Enter Initial Balance: Rs. ";
        cin >> balance;

        cout << "\nAccount information saved successfully!\n";
    }

    void show() const {
        cout << "\nACCOUNT DETAILS\n";
        cout << "----------------------------------\n";
        cout << "Bank Name         : " << bankName << "\n";
        cout << "Branch            : " << branch << "\n";
        cout << "Account Number    : " << accNo << "\n";
        cout << "Account Holder    : " << name << "\n";
        cout << "Current Balance   : Rs. "
             << fixed << setprecision(2) << balance << "\n";
        cout << "----------------------------------\n";

        if (balance < MIN_BALANCE)
            cout << "WARNING: Balance below minimum Rs. "
                 << MIN_BALANCE << "!\n";
    }

    void deposit(float amt) { balance += amt; }

    bool withdraw(float amt) {
        if (balance - amt >= MIN_BALANCE) {
            balance -= amt;
            return true;
        }
        return false;
    }

    int getAccNo() const { return accNo; }
};

void createAccount() {
    Account acc;
    acc.create();

    ofstream out("bank.dat", ios::binary | ios::app);
    out.write(reinterpret_cast<char*>(&acc), sizeof(acc));
    out.close();

    cout << "\nAccount Created Successfully!\n";
}

void showAccount(int num) {
    Account acc;
    ifstream in("bank.dat", ios::binary);

    bool found = false;

    while (in.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        if (acc.getAccNo() == num) {
            acc.show();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nAccount Not Found.\n";

    in.close();
}

void updateAccount(int num, float amt, bool isDeposit) {
    Account acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    bool found = false;

    while (file.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        if (acc.getAccNo() == num) {

            streampos pos = file.tellg();
            pos -= static_cast<streamoff>(sizeof(acc));

            if (isDeposit) {
                acc.deposit(amt);
                logTransaction(num, "DEPOSIT", amt);
            }
            else {
                if (acc.withdraw(amt))
                    logTransaction(num, "WITHDRAW", amt);
                else {
                    cout << "\nMinimum balance must be Rs. "
                         << MIN_BALANCE << endl;
                    file.close();
                    return;
                }
            }

            file.seekp(pos);
            file.write(reinterpret_cast<char*>(&acc), sizeof(acc));

            cout << "\nTransaction Successful.\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nAccount Not Found.\n";

    file.close();
}

void transferAmount(int fromAcc, int toAcc, float amt) {
    Account from, to;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    streampos posFrom, posTo;
    bool foundFrom = false, foundTo = false;

    while (file.read(reinterpret_cast<char*>(&from), sizeof(from))) {
        if (from.getAccNo() == fromAcc) {
            posFrom = file.tellg();
            posFrom -= static_cast<streamoff>(sizeof(from));
            foundFrom = true;
            break;
        }
    }

    if (!foundFrom) {
        cout << "\nSender Account Not Found.\n";
        file.close();
        return;
    }

    file.clear();
    file.seekg(0);

    while (file.read(reinterpret_cast<char*>(&to), sizeof(to))) {
        if (to.getAccNo() == toAcc) {
            posTo = file.tellg();
            posTo -= static_cast<streamoff>(sizeof(to));
            foundTo = true;
            break;
        }
    }

    if (!foundTo) {
        cout << "\nReceiver Account Not Found.\n";
        file.close();
        return;
    }

    if (!from.withdraw(amt)) {
        cout << "\nInsufficient Balance.\n";
        file.close();
        return;
    }

    to.deposit(amt);

    file.seekp(posFrom);
    file.write(reinterpret_cast<char*>(&from), sizeof(from));

    file.seekp(posTo);
    file.write(reinterpret_cast<char*>(&to), sizeof(to));

    logTransaction(fromAcc, "TRANSFER", amt, toAcc);

    cout << "\nAmount Transferred Successfully!\n";
    file.close();
}


void deleteAccount(int num) {
    Account acc;

    ifstream in("bank.dat", ios::binary);
    ofstream out("temp.dat", ios::binary);

    bool found = false;

    while (in.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        if (acc.getAccNo() != num)
            out.write(reinterpret_cast<char*>(&acc), sizeof(acc));
        else
            found = true;
    }

    in.close();
    out.close();

    remove("bank.dat");
    rename("temp.dat", "bank.dat");

    if (found)
        cout << "\nAccount Deleted Successfully!\n";
    else
        cout << "\nAccount Not Found.\n";
}

void updateAccountInfo(int num) {
    Account acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    bool found = false;

    while (file.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        if (acc.getAccNo() == num) {

            streampos pos = file.tellg();
            pos -= static_cast<streamoff>(sizeof(acc));

            cout << "\nCurrent Info:";
            acc.show();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nEnter New Bank Name: ";
            cin.getline(acc.bankName, 50);

            cout << "Enter New Branch Name: ";
            cin.getline(acc.branch, 50);

            cout << "Enter New Account Holder Name: ";
            cin.getline(acc.name, 50);

            file.seekp(pos);
            file.write(reinterpret_cast<char*>(&acc), sizeof(acc));

            cout << "\nAccount Info Updated Successfully!\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nAccount Not Found.\n";

    file.close();
}

void viewTransactionHistory() {
    ifstream log("transactions.txt");
    string line;

    cout << "\nTRANSACTION HISTORY\n";
    cout << "----------------------------------\n";

    while (getline(log, line))
        cout << line << endl;

    log.close();
}

// ================= MAIN =================
int main() {
    int choice, accNo, toAcc;
    float amt;

    do {
        cout << "\n====================================\n";
        cout << "         BANK ACCOUNT SYSTEM        \n";
        cout << "====================================\n";
        cout << "1. Create Account\n";
        cout << "2. Show Account\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Transfer Amount\n";
        cout << "6. Delete Account\n";
        cout << "7. View Transaction History\n";
        cout << "8. Exit\n";
        cout << "9. Update Account Info\n";
        cout << "------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: createAccount(); break;
            case 2: cout << "Enter Account Number: "; cin >> accNo; showAccount(accNo); break;
            case 3: cout << "Enter Account Number: "; cin >> accNo;
                    cout << "Enter Amount to Deposit: Rs. "; cin >> amt;
                    updateAccount(accNo, amt, true); break;
            case 4: cout << "Enter Account Number: "; cin >> accNo;
                    cout << "Enter Amount to Withdraw: Rs. "; cin >> amt;
                    updateAccount(accNo, amt, false); break;
            case 5: cout << "Enter Sender Account Number: "; cin >> accNo;
                    cout << "Enter Receiver Account Number: "; cin >> toAcc;
                    cout << "Enter Amount to Transfer: Rs. "; cin >> amt;
                    transferAmount(accNo, toAcc, amt); break;
            case 6: cout << "Enter Account Number to Delete: "; cin >> accNo;
                    deleteAccount(accNo); break;
            case 7: viewTransactionHistory(); break;
            case 8: cout << "\nExiting Program. Thank You!\n"; break;
            case 9: cout << "Enter Account Number to Update Info: "; cin >> accNo;
                    updateAccountInfo(accNo); break;
            default: cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}

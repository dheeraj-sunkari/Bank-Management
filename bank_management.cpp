#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>

using namespace std;

// ─────────────────────────────────────────────
//  Account Class (OOP)
// ─────────────────────────────────────────────
class Account {
private:
    int    accNumber;
    string holderName;
    string phone;
    string accType;   // Savings / Current
    double balance;

public:
    // ── Constructors ──
    Account() {}
    Account(int no, string name, string ph, string type, double bal)
        : accNumber(no), holderName(name), phone(ph), accType(type), balance(bal) {}

    // ── Getters ──
    int    getAccNumber()  const { return accNumber;  }
    string getHolderName() const { return holderName; }
    string getPhone()      const { return phone;      }
    string getAccType()    const { return accType;    }
    double getBalance()    const { return balance;    }

    // ── Setters ──
    void setHolderName(const string& n) { holderName = n; }
    void setPhone(const string& p)      { phone = p;      }
    void setAccType(const string& t)    { accType = t;    }

    // ── Core Banking Operations ──
    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    // ── File I/O ──
    void writeToFile(ofstream& fout) const {
        fout << accNumber   << "\n"
             << holderName  << "\n"
             << phone       << "\n"
             << accType     << "\n"
             << fixed << setprecision(2) << balance << "\n";
    }

    bool readFromFile(ifstream& fin) {
        if (!(fin >> accNumber)) return false;
        fin.ignore();
        getline(fin, holderName);
        getline(fin, phone);
        getline(fin, accType);
        fin >> balance;
        fin.ignore();
        return true;
    }

    // ── Display ──
    void display() const {
        cout << "\n┌─────────────────────────────────────┐\n";
        cout << "│         ACCOUNT DETAILS             │\n";
        cout << "├─────────────────────────────────────┤\n";
        cout << "│ Acc No   : " << left << setw(26) << accNumber   << "│\n";
        cout << "│ Name     : " << setw(26)          << holderName  << "│\n";
        cout << "│ Phone    : " << setw(26)          << phone       << "│\n";
        cout << "│ Type     : " << setw(26)          << accType     << "│\n";
        cout << "│ Balance  : Rs." << setw(23)
             << fixed << setprecision(2) << balance  << "│\n";
        cout << "└─────────────────────────────────────┘\n";
    }
};

// ─────────────────────────────────────────────
//  Bank Class (OOP)
// ─────────────────────────────────────────────
class Bank {
private:
    const string FILE_NAME = "bank_records.dat";
    vector<Account> accounts;

    // ── Load all from file ──
    void load() {
        accounts.clear();
        ifstream fin(FILE_NAME);
        if (!fin.is_open()) return;
        Account a;
        while (a.readFromFile(fin))
            accounts.push_back(a);
        fin.close();
    }

    // ── Save all to file ──
    void save() {
        ofstream fout(FILE_NAME);
        for (const auto& a : accounts)
            a.writeToFile(fout);
        fout.close();
    }

    // ── Find account index by number ──
    int findIndex(int accNo) {
        for (int i = 0; i < (int)accounts.size(); i++)
            if (accounts[i].getAccNumber() == accNo)
                return i;
        return -1;
    }

    // ── Generate next account number ──
    int nextAccNo() {
        return accounts.empty() ? 1001 : accounts.back().getAccNumber() + 1;
    }

public:
    Bank() { load(); }

    // ─────────────────────────────────────────
    //  1. Create Account
    // ─────────────────────────────────────────
    void createAccount() {
        string name, phone, type;
        double initialDeposit;

        cout << "\n--- Create New Account ---\n";
        int newAccNo = nextAccNo();
        cout << "Auto Account Number : " << newAccNo << "\n";

        cin.ignore();
        cout << "Enter Full Name     : "; getline(cin, name);
        cout << "Enter Phone Number  : "; getline(cin, phone);

        cout << "Account Type (1-Savings / 2-Current): ";
        int ch; cin >> ch;
        type = (ch == 2) ? "Current" : "Savings";

        cout << "Initial Deposit (Rs): "; cin >> initialDeposit;
        if (initialDeposit < 0) initialDeposit = 0;

        Account a(newAccNo, name, phone, type, initialDeposit);
        accounts.push_back(a);
        save();

        cout << "\n✔ Account created! Your Account Number: " << newAccNo << "\n";
    }

    // ─────────────────────────────────────────
    //  2. Deposit
    // ─────────────────────────────────────────
    void deposit() {
        int accNo; double amount;
        cout << "\n--- Deposit Money ---\n";
        cout << "Enter Account Number : "; cin >> accNo;

        int idx = findIndex(accNo);
        if (idx == -1) { cout << "\nAccount not found!\n"; return; }

        cout << "Enter Deposit Amount : Rs. "; cin >> amount;

        if (accounts[idx].deposit(amount)) {
            save();
            cout << "\n✔ Deposited Rs." << fixed << setprecision(2) << amount << " successfully!\n";
            cout << "   New Balance: Rs." << accounts[idx].getBalance() << "\n";
        } else {
            cout << "\n✘ Invalid amount!\n";
        }
    }

    // ─────────────────────────────────────────
    //  3. Withdraw
    // ─────────────────────────────────────────
    void withdraw() {
        int accNo; double amount;
        cout << "\n--- Withdraw Money ---\n";
        cout << "Enter Account Number  : "; cin >> accNo;

        int idx = findIndex(accNo);
        if (idx == -1) { cout << "\nAccount not found!\n"; return; }

        cout << "Current Balance       : Rs." << fixed << setprecision(2)
             << accounts[idx].getBalance() << "\n";
        cout << "Enter Withdraw Amount : Rs. "; cin >> amount;

        if (accounts[idx].withdraw(amount)) {
            save();
            cout << "\n✔ Withdrawn Rs." << fixed << setprecision(2) << amount << " successfully!\n";
            cout << "   Remaining Balance: Rs." << accounts[idx].getBalance() << "\n";
        } else {
            cout << "\n✘ Insufficient balance or invalid amount!\n";
        }
    }

    // ─────────────────────────────────────────
    //  4. Check Balance
    // ─────────────────────────────────────────
    void checkBalance() {
        int accNo;
        cout << "\n--- Balance Inquiry ---\n";
        cout << "Enter Account Number : "; cin >> accNo;

        int idx = findIndex(accNo);
        if (idx == -1) { cout << "\nAccount not found!\n"; return; }

        accounts[idx].display();
    }

    // ─────────────────────────────────────────
    //  5. Display All Accounts
    // ─────────────────────────────────────────
    void displayAll() {
        if (accounts.empty()) { cout << "\nNo accounts found.\n"; return; }

        cout << "\n" << left
             << setw(8)  << "AccNo"
             << setw(22) << "Name"
             << setw(14) << "Phone"
             << setw(10) << "Type"
             << setw(12) << "Balance(Rs)"
             << "\n" << string(66, '-') << "\n";

        for (const auto& a : accounts) {
            cout << left
                 << setw(8)  << a.getAccNumber()
                 << setw(22) << a.getHolderName()
                 << setw(14) << a.getPhone()
                 << setw(10) << a.getAccType()
                 << fixed << setprecision(2) << a.getBalance()
                 << "\n";
        }
        cout << "\nTotal Accounts: " << accounts.size() << "\n";
    }

    // ─────────────────────────────────────────
    //  6. Update Account
    // ─────────────────────────────────────────
    void updateAccount() {
        int accNo;
        cout << "\n--- Update Account ---\n";
        cout << "Enter Account Number : "; cin >> accNo;

        int idx = findIndex(accNo);
        if (idx == -1) { cout << "\nAccount not found!\n"; return; }

        accounts[idx].display();

        string tmp;
        cin.ignore();
        cout << "\nLeave blank to keep existing value.\n";

        cout << "New Name  [" << accounts[idx].getHolderName() << "]: ";
        getline(cin, tmp);
        if (!tmp.empty()) accounts[idx].setHolderName(tmp);

        cout << "New Phone [" << accounts[idx].getPhone() << "]: ";
        getline(cin, tmp);
        if (!tmp.empty()) accounts[idx].setPhone(tmp);

        cout << "New Type  (Savings/Current) [" << accounts[idx].getAccType() << "]: ";
        getline(cin, tmp);
        if (!tmp.empty()) accounts[idx].setAccType(tmp);

        save();
        cout << "\n✔ Account updated successfully!\n";
    }

    // ─────────────────────────────────────────
    //  7. Delete Account
    // ─────────────────────────────────────────
    void deleteAccount() {
        int accNo;
        cout << "\n--- Delete Account ---\n";
        cout << "Enter Account Number : "; cin >> accNo;

        int idx = findIndex(accNo);
        if (idx == -1) { cout << "\nAccount not found!\n"; return; }

        accounts[idx].display();
        cout << "Are you sure? (y/n): ";
        char confirm; cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            accounts.erase(accounts.begin() + idx);
            save();
            cout << "\n✔ Account deleted successfully!\n";
        } else {
            cout << "\nDeletion cancelled.\n";
        }
    }
};

// ─────────────────────────────────────────────
//  Menu
// ─────────────────────────────────────────────
void showMenu() {
    cout << "\n╔══════════════════════════════════╗\n";
    cout << "║    BANK MANAGEMENT APPLICATION   ║\n";
    cout << "╠══════════════════════════════════╣\n";
    cout << "║  1. Create New Account           ║\n";
    cout << "║  2. Deposit Money                ║\n";
    cout << "║  3. Withdraw Money               ║\n";
    cout << "║  4. Check Balance                ║\n";
    cout << "║  5. Display All Accounts         ║\n";
    cout << "║  6. Update Account               ║\n";
    cout << "║  7. Delete Account               ║\n";
    cout << "║  8. Exit                         ║\n";
    cout << "╚══════════════════════════════════╝\n";
    cout << "Enter your choice: ";
}

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main() {
    Bank bank;
    int choice;

    cout << "\n  Welcome to Bank Management System\n";

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.deposit();       break;
            case 3: bank.withdraw();      break;
            case 4: bank.checkBalance();  break;
            case 5: bank.displayAll();    break;
            case 6: bank.updateAccount(); break;
            case 7: bank.deleteAccount(); break;
            case 8: cout << "\nThank you for using Bank Management System!\n"; break;
            default: cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 8);

    return 0;
}

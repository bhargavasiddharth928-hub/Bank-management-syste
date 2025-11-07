#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

// -------- Base Class --------
class Account {
protected:
    string name;
    int accNo;
    float balance;
    static int count;
public:
    Account(string n = "Unknown", float b = 0) {
        name = n;
        balance = b;
        accNo = ++count;
    }
    virtual void deposit(float amt) {
        balance += amt;
        cout << "Deposited " << amt << " successfully.\n";
    }
    virtual void withdraw(float amt) {
        if (amt > balance)
            throw runtime_error("Insufficient Balance!");
        balance -= amt;
        cout << "Withdrawn " << amt << " successfully.\n";
    }
    virtual void display() {
        cout << "Account No: " << accNo << " | Name: " << name << " | Balance: " << balance << endl;
    }
    float getBalance() const { return balance; }
    string getName() const { return name; }
    int getAccNo() const { return accNo; }

    friend void showBalance(Account a);
};

int Account::count = 1000;

void showBalance(Account a) {
    cout << "Balance of " << a.name << " is: " << a.balance << endl;
}

// -------- Derived Class --------
class SavingsAccount : public Account {
    float interestRate;
public:
    SavingsAccount(string n, float b, float rate = 4.0)
        : Account(n, b), interestRate(rate) {}
    void applyInterest() {
        balance += balance * (interestRate / 100);
    }
    void display() override {
        cout << "[Savings] Acc No: " << accNo << " | Name: " << name
             << " | Balance: " << balance << " | Rate: " << interestRate << "%\n";
    }
};

// -------- Bank Class --------
class Bank {
    vector<Account*> accounts;
public:
    void createAccount() {
        string name;
        float bal;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Initial Balance: ";
        cin >> bal;
        accounts.push_back(new SavingsAccount(name, bal));
        cout << "Account Created Successfully!\n";
    }

    void listAccounts() {
        cout << "\n--- All Accounts ---\n";
        for (auto a : accounts) a->display();
    }

    void saveToFile() {
        ofstream out("accounts.txt");
        for (auto a : accounts)
            out << a->getAccNo() << "," << a->getName() << "," << a->getBalance() << endl;
        out.close();
        cout << "Data saved to file.\n";
    }

    void loadFromFile() {
        ifstream in("accounts.txt");
        string name; float bal; int no;
        while (in >> no) {
            char comma;
            in >> comma >> name >> comma >> bal;
            accounts.push_back(new SavingsAccount(name, bal));
        }
        in.close();
    }

    ~Bank() {
        for (auto a : accounts) delete a;
    }
};

// -------- Template Example --------
template <typename T>
void logAction(T msg) {
    cout << "[LOG]: " << msg << endl;
}

// -------- Main Function --------
int main() {
    Bank b;
    int choice;
    do {
        cout << "\n===== BANK MENU =====\n";
        cout << "1. Create Account\n2. Display Accounts\n3. Save Data\n4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        try {
            switch (choice) {
                case 1: b.createAccount(); logAction("New Account Created"); break;
                case 2: b.listAccounts(); break;
                case 3: b.saveToFile(); break;
                case 4: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    } while (choice != 4);

    return 0;
}

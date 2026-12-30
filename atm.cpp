
#include "system.hpp"

// Load account details from file
bool Account::load(ifstream& in) {
    return static_cast<bool>(in >> number >> pin >> balance);
}

// Save account details to file
void Account::save(ofstream& out) {
    out << number << " " << pin << " " << balance << endl;
}

// Check account number and PIN
bool Account::matches(int typedNumber, int typedPin) {
    return number == typedNumber && pin == typedPin;
}

// Return account number
int Account::getNumber() {
    return number;
}

// Return account balance
int Account::getBalance() {
    return balance;
}

// Deduct withdrawal amount
void Account::take(int amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
    }
}

// Load all accounts
int loadAccounts(Account users[]) {
    ifstream in("account.txt");

    if (!in) {
        cout << "Unable to open account file.\n";
        return 0;
    }

    int total = 0;

    while (total < MAX_ACCOUNTS && users[total].load(in)) {
        total++;
    }

    in.close();
    return total;
}

// Save all accounts
void saveAccounts(Account users[], int total) {
    ofstream out("account.txt");

    if (!out) {
        cout << "Unable to save account file.\n";
        return;
    }

    for (int i = 0; i < total; i++) {
        users[i].save(out);
    }

    out.close();
}

// Login using account number and PIN
int login(Account users[], int total) {
    int accountNumber, pin;

    cout << "\nEnter account number: ";
    cin >> accountNumber;

    cout << "Enter PIN: ";
    cin >> pin;

    for (int i = 0; i < total; i++) {
        if (users[i].matches(accountNumber, pin)) {
            cout << "\nLogin successful!\n";
            return i;
        }
    }

    cout << "\nInvalid account number or PIN.\n";
    return -1;
}

// Display banknotes dispensed
void giveNotes(int amount) {
    int notes[] = {100, 50, 20, 10};

    cout << "\nCash dispensed:\n";

    for (int i = 0; i < 4; i++) {
        int count = amount / notes[i];
        amount %= notes[i];

        if (count > 0) {
            cout << "RM" << notes[i] << " x " << count << endl;
        }
    }
}

// Save withdrawal transaction
void saveWithdrawal(int number, int amount) {
    ofstream out("withdrawals.txt", ios::app);

    if (!out) {
        cout << "Unable to save withdrawal record.\n";
        return;
    }

    out << number << " RM" << amount << endl;
    out.close();
}

// Main ATM withdrawal function
void withdrawCash() {
    Account users[MAX_ACCOUNTS];

    int total = loadAccounts(users);

    if (total == 0) {
        cout << "\nNo accounts available.\n";
        return;
    }

    int index = login(users, total);

    if (index == -1) {
        return;
    }

    cout << "\nCurrent balance: RM"
         << users[index].getBalance() << endl;

    int amount;

    cout << "Enter withdrawal amount (RM): ";
    cin >> amount;

    if (amount <= 0 || amount % 10 != 0) {
        cout << "\nInvalid amount. Please enter multiples of RM10.\n";
        return;
    }

    if (amount > users[index].getBalance()) {
        cout << "\nInsufficient balance.\n";
        return;
    }

    users[index].take(amount);

    saveAccounts(users, total);
    giveNotes(amount);
    saveWithdrawal(users[index].getNumber(), amount);

    cout << "\nWithdrawal successful!\n";
    cout << "Remaining balance: RM"
         << users[index].getBalance() << endl;
}

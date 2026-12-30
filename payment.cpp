#include "system.hpp"

// By: <Name> (<Matric No>)
// Purpose: validate inserted money denomination (whole RM)
bool isValidMoney(int money) {
    if (money <= 0) return false;
    return money == 1 || money == 5 || money == 10 ||
           money == 20 || money == 50 || money == 100;
}

// By: <Name> (<Matric No>)
// Purpose: collect money until price is met; returns change, or -1 if cancelled
int payMoney(int price) {
    if (price <= 0) return 0;

    int inserted = 0;
    while (inserted < price) {
        int remaining = price - inserted;
        cout << "Remaining to pay: RM" << toRM(remaining) << endl;
        cout << "Insert money (1, 5, 10, 20, 50, 100; 0 to cancel): ";

        int money;
        if (!(cin >> money)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Wrong input. Try again.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (money == 0) {
            cout << "Cancelled. Returning RM" << toRM(inserted) << endl;
            return -1;
        }

        if (!isValidMoney(money)) {
            cout << "Invalid note/coin. Use 1, 5, 10, 20, 50, or 100.\n";
            continue;
        }

        inserted += money;
    }

    return inserted - price;
}

// By: <Name> (<Matric No>)
// Purpose: print change breakdown in RM notes/coins
void giveChange(int change) {
    if (change <= 0) {
        cout << "No change.\n";
        return;
    }

    int denoms[] = {100, 50, 20, 10, 5, 1};
    cout << "Change: RM" << toRM(change) << endl;

    for (int i = 0; i < 6; i++) {
        int count = change / denoms[i];
        change %= denoms[i];
        if (count > 0) {
            cout << "  RM" << denoms[i] << " x " << count << endl;
        }
    }
}

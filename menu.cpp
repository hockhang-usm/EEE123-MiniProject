#include "system.hpp"

// By: <Name> (<Matric No>)
// Purpose: read a whole number from low to high
int readNumber(int low, int high) {
    int number;
    while (true) {
        cin >> number;
        if (cin.eof()) exit(0);
        bool ok = !cin.fail() && number >= low && number <= high;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (ok) return number;
        cout << "Wrong input. Enter " << low << " to " << high << ": ";
    }
}

// By: <Name> (<Matric No>)
// Purpose: read products from a file, return how many
int loadProducts(const string& file, string code[], string name[], int price[], int stock[]) {
    ifstream in(file);
    int total = 0;
    while (total < MAX_ITEMS && in >> code[total] >> price[total] >> stock[total]) {
        getline(in >> ws, name[total]);
        total++;
    }
    return total;
}

// By: <Name> (<Matric No>)
// Purpose: save products to a file
void saveProducts(const string& file, const string code[], const string name[],
                  const int price[], const int stock[], int total) {
    ofstream out(file);
    for (int i = 0; i < total; i++)
        out << code[i] << " " << price[i] << " " << stock[i] << " " << name[i] << endl;
}

// By: <Name> (<Matric No>)
// Purpose: show the menu as a table
void showMenu(const string name[], const int price[], const int stock[], int total) {
    printLine();
    for (int i = 0; i < total; i++) {
        cout << left << setw(4) << i + 1 << setw(20) << name[i]
             << "RM" << setw(8) << toRM(price[i])
             << (stock[i] > 0 ? to_string(stock[i]) + " left" : "SOLD OUT") << endl;
    }
    printLine();
}

// By: <Name> (<Matric No>)
// Purpose: show products from cheapest to dearest (selection sort)
void showByPrice(const string name[], const int price[], int total) {
    int order[MAX_ITEMS];
    for (int i = 0; i < total; i++) order[i] = i;
    for (int i = 0; i < total - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < total; j++)
            if (price[order[j]] < price[order[smallest]]) smallest = j;
        int temp = order[i];
        order[i] = order[smallest];
        order[smallest] = temp;
    }
    for (int i = 0; i < total; i++)
        cout << name[order[i]] << "  RM" << toRM(price[order[i]]) << endl;
}

// By: <Name> (<Matric No>)
// Purpose: add stock to one product
void restock(int stock[], const string name[], const int price[], int total) {
    showMenu(name, price, stock, total);
    int i = chooseItem(total);
    if (i < 0) return;
    cout << "Add how many (1-100): ";
    stock[i] += readNumber(1, 100);
}

// By: <Name> (<Matric No>)
// Purpose: check the admin password (C-string)
bool checkAdmin() {
    char password[20];
    cout << "Admin password: ";
    cin.getline(password, 20);
    if (cin.eof()) exit(0);
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return strcmp(password, "admin123") == 0;
}

// By: <Name> (<Matric No>)
// Purpose: main menu, joins all the parts
void runMenu(int argc, char* argv[]) {
    string file = (argc > 1) ? argv[1] : "products.txt";
    string code[MAX_ITEMS], name[MAX_ITEMS];
    int price[MAX_ITEMS], stock[MAX_ITEMS];
    int total = loadProducts(file, code, name, price, stock);
    if (total == 0) {
        cout << "Cannot read " << file << endl;
        return;
    }
    cout << fixed << setprecision(2);
    int choice;
    do {
        cout << "\n" << SHOP_NAME << "\n1. Buy food\n2. Price list\n3. Withdraw cash\n"
             << "4. Restock (admin)\n5. Sales report (admin)\n0. Exit\nChoice: ";
        choice = readNumber(0, 5);
        switch (choice) {
            case 1: {
                showMenu(name, price, stock, total);
                int i = chooseItem(total);
                if (i < 0) break;
                int qty = chooseQuantity(stock[i]);
                if (qty == 0) break;
                int change = payMoney(price[i] * qty);
                if (change < 0) break;              // cancelled
                giveChange(change);
                stock[i] -= qty;
                printReceipt(name[i], price[i], qty, change);
                saveSale(code[i], qty, price[i] * qty);
                saveProducts(file, code, name, price, stock, total);
            }
            break;
            case 2:
                showByPrice(name, price, total);
                break;
            case 3:
                withdrawCash();
                break;
            case 4:
                if (checkAdmin()) {
                    restock(stock, name, price, total);
                    saveProducts(file, code, name, price, stock, total);
                } else cout << "Wrong password.\n";
                break;
            case 5:
                if (checkAdmin()) salesReport(code, name, total);
                else cout << "Wrong password.\n";
                break;
        }
    } while (choice != 0);
}

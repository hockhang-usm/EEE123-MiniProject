// Shared list (Member 1)
// Assumptions: up to 50 products, unlimited change, up to 50 bank accounts, all money in whole RM
#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <limits>
using namespace std;

#define SHOP_NAME "SMART VENDING"
const int MAX_ITEMS = 50;
const int MAX_ACCOUNTS = 50;

class Account {                 // extra topic: data encapsulation
private:
    int number;
    int pin;
    int balance;                // in RM
public:
    bool load(ifstream& in);
    void save(ofstream& out);
    bool matches(int typedNumber, int typedPin);
    int getNumber();
    int getBalance();
    void take(int amount);
};

// Member 1
int readNumber(int low, int high);
int loadProducts(const string& file, string code[], string name[], int price[], int stock[]);
void saveProducts(const string& file, const string code[], const string name[],
                  const int price[], const int stock[], int total);
void showMenu(const string name[], const int price[], const int stock[], int total);
void showByPrice(const string name[], const int price[], int total);
void restock(int stock[], const string name[], const int price[], int total);
bool checkAdmin();
void runMenu(int argc, char* argv[]);

// Member 2
int chooseItem(int total);
int chooseQuantity(int stock);
void printLine(int length = 40);
void printReceipt(const string& name, int price, int qty, int change);
void saveSale(const string& code, int qty, int totalRM);
void salesReport(const string code[], const string name[], int total);

// Member 3
double toRM(int amountRM);      // converts int RM to double for formatting (do NOT divide by 100)
bool isValidMoney(int money);
int payMoney(int price);
void giveChange(int change);

// Member 4
int loadAccounts(Account users[]);
void saveAccounts(Account users[], int total);
int login(Account users[], int total);
void giveNotes(int amount);
void saveWithdrawal(int number, int amount);
void withdrawCash();

#endif

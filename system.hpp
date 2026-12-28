// Shared list (Member 1)
// Assumptions: up to 50 products, unlimited change, one bank account, money in sen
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

class Account {                 // extra topic: data encapsulation
private:
    int pin;
    int balance;                // in RM
public:
    void load();
    void save();
    bool checkPin(int typed);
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
void saveSale(const string& code, int qty, int sen);
void salesReport(const string code[], const string name[], int total);
// Member 3
double toRM(int sen);
bool isValidMoney(int money);
int payMoney(int price);
void giveChange(int change);
// Member 4
bool login(Account& user);
void giveNotes(int amount);
void saveWithdrawal(int amount);
void withdrawCash();
#endif

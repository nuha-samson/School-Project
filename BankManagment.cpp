#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>
using namespace std;

// =============================================
// BANK ACCOUNT CLASS
// =============================================

class BankAccount
{
private:
    int accountNumber;
    string holderName;
    double balance;

public:
    // Constructors
    BankAccount()
    {
        accountNumber = 0;
        holderName = "";
        balance = 0.0;
    }

    BankAccount(int accNo, string name, double bal)
    {
        accountNumber = accNo;
        holderName = name;
        balance = bal;
    }

    // Getters
    int getAccountNumber() { return accountNumber; }
    string getHolderName() { return holderName; }
    double getBalance() { return balance; }

    // Setters
    void setAccountNumber(int accNo) { accountNumber = accNo; }
    void setHolderName(string name) { holderName = name; }
    void setBalance(double bal) { balance = bal; }

    // Core operations
    bool deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << " Deposit amount must be greater than zero!" << endl;
            return false;
        }
        balance += amount;
        cout << " Successfully deposited $" << fixed << setprecision(2) << amount << endl;
        cout << "   New balance: $" << balance << endl;
        return true;
    }

    bool withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "Withdrawal amount must be greater than zero!" << endl;
            return false;
        }
        if (amount > balance)
        {
            cout << "   Insufficient balance!" << endl;
            cout << "   Your current balance is: $" << balance << endl;
            return false;
        }
        balance -= amount;
        cout << " Successfully withdrew $" << fixed << setprecision(2) << amount << endl;
        cout << "   Remaining balance: $" << balance << endl;
        return true;
    }

    void displayBalance()
    {
        cout << "\n====================================================================" << endl;
        cout << "                        ACCOUNT SUMMARY                             " << endl;
        cout << "====================================================================" << endl;
        cout << " Account Number: " << setw(15) << accountNumber << endl;
        cout << " Holder Name:    " << setw(15) << holderName << endl;
        cout << " Current Balance: $" << setw(12) << fixed << setprecision(2) << balance << endl;
        cout << "====================================================================" << endl;
    }
};

// =============================================
// GLOBAL VARIABLES
// =============================================

const int MAX_ACCOUNTS = 100;
BankAccount accounts[MAX_ACCOUNTS];
int accountCount = 0;

// =============================================
// UTILITY FUNCTIONS
// =============================================

void clearInputStream()
{
    cin.clear();
    cin.ignore(10000, '\n');
}

bool isValidName(string name)
{
    if (name.empty())
        return false;
    for (char c : name)
        if (!isalpha(c) && c != ' ')
            return false;
    return true;
}

int getValidAccountNumber()
{
    int accNo;
    while (true)
    {
        cout << "  Enter Account Number: ";
        cin >> accNo;
        if (cin.fail())
        {
            cin.clear();
            clearInputStream();
            cout << "  Please enter a valid NUMBER!" << endl;
        }
        else if (accNo <= 0)
        {
            clearInputStream();
            cout << "  Account number must be POSITIVE!" << endl;
        }
        else
        {
            clearInputStream();
            return accNo;
        }
    }
}

string getValidName()
{
    string name;
    while (true)
    {
        cout << " Enter Holder Name: ";
        getline(cin, name);
        if (name.empty())
            cout << "  Name cannot be EMPTY!" << endl;
        else if (!isValidName(name))
            cout << "  Name can only contain LETTERS and SPACES!" << endl;
        else
            return name;
    }
}

double getValidAmount(string action)
{
    double amount;
    while (true)
    {
        cout << " Enter amount to " << action << ": $";
        cin >> amount;
        if (cin.fail())
        {
            cin.clear();
            clearInputStream();
            cout << "  Please enter a valid NUMBER!" << endl;
        }
        else if (amount <= 0)
        {
            clearInputStream();
            cout << "  Amount must be POSITIVE!" << endl;
        }
        else
        {
            clearInputStream();
            return amount;
        }
    }
}

bool accountExists(int accNo)
{
    for (int i = 0; i < accountCount; i++)
        if (accounts[i].getAccountNumber() == accNo)
            return true;
    return false;
}

int findAccountIndex(int accNo)
{
    for (int i = 0; i < accountCount; i++)
        if (accounts[i].getAccountNumber() == accNo)
            return i;
    return -1;
}

// =============================================
// FILE HANDLING
// =============================================

void saveAccountToFile(BankAccount acc)
{
    ofstream outFile("accounts.txt", ios::app);
    if (!outFile)
    {
        cout << "  Cannot open file for writing!" << endl;
        return;
    }
    outFile << "Account Number: " << acc.getAccountNumber() << endl;
    outFile << "Full Name: " << acc.getHolderName() << endl;
    outFile << "Balance: $" << fixed << setprecision(2) << acc.getBalance() << endl;
    outFile << "--------------------------" << endl;
    outFile.close();
    cout << " Account saved to file successfully!" << endl;
}

void loadAllAccountsFromFile()
{
    ifstream inFile("accounts.txt");
    if (!inFile)
    {
        cout << " No existing accounts found. Starting fresh." << endl;
        return;
    }

    accountCount = 0;
    string line;
    int accNo;
    string name;
    double bal;

    while (getline(inFile, line))
    {
        if (line.find("Account Number: ") == 0)
        {
            accNo = stoi(line.substr(17));
            getline(inFile, line);
            name = line.substr(11);
            getline(inFile, line);
            bal = stod(line.substr(10));
            getline(inFile, line); // Skip separator

            if (accountCount < MAX_ACCOUNTS)
            {
                accounts[accountCount] = BankAccount(accNo, name, bal);
                accountCount++;
            }
        }
    }
    inFile.close();
    cout << " Loaded " << accountCount << " accounts from file." << endl;
}

void updateAllAccountsToFile()
{
    ofstream outFile("accounts.txt");
    if (!outFile)
    {
        cout << "  Cannot open file for writing!" << endl;
        return;
    }
    for (int i = 0; i < accountCount; i++)
    {
        outFile << "Account Number: " << accounts[i].getAccountNumber() << endl;
        outFile << "Full Name: " << accounts[i].getHolderName() << endl;
        outFile << "Balance: $" << fixed << setprecision(2) << accounts[i].getBalance() << endl;
        outFile << "--------------------------" << endl;
    }
    outFile.close();
    cout << " All accounts saved to file successfully!" << endl;
}

// =============================================
// BANKING OPERATIONS
// =============================================

void createAccount()
{
    if (accountCount >= MAX_ACCOUNTS)
    {
        cout << "  Maximum number of accounts reached (" << MAX_ACCOUNTS << ")!" << endl;
        return;
    }

    cout << "\n====================================================================" << endl;
    cout << "                       CREATE NEW ACCOUNT                           " << endl;
    cout << "====================================================================" << endl;

    int accNo = getValidAccountNumber();
    if (accountExists(accNo))
    {
        cout << "  Account number " << accNo << " already exists!" << endl;
        return;
    }

    string name = getValidName();
    double initialDeposit = getValidAmount("deposit as initial balance");

    accounts[accountCount] = BankAccount(accNo, name, initialDeposit);
    saveAccountToFile(accounts[accountCount]);
    accountCount++;

    cout << "\n ACCOUNT CREATED SUCCESSFULLY!" << endl;
    accounts[accountCount - 1].displayBalance();
}

void depositMoney()
{
    if (accountCount == 0)
    {
        cout << "  No accounts exist. Please create an account first!" << endl;
        return;
    }

    cout << "\n====================================================================" << endl;
    cout << "                         DEPOSIT MONEY                              " << endl;
    cout << "====================================================================" << endl;

    int accNo = getValidAccountNumber();
    int index = findAccountIndex(accNo);

    if (index == -1)
    {
        cout << "  Account number " << accNo << " not found!" << endl;
        return;
    }

    accounts[index].displayBalance();
    double amount = getValidAmount("deposit");

    if (accounts[index].deposit(amount))
        updateAllAccountsToFile();
}

void withdrawMoney()
{
    if (accountCount == 0)
    {
        cout << "  No accounts exist. Please create an account first!" << endl;
        return;
    }

    cout << "\n====================================================================" << endl;
    cout << "                        WITHDRAW MONEY                              " << endl;
    cout << "====================================================================" << endl;

    int accNo = getValidAccountNumber();
    int index = findAccountIndex(accNo);

    if (index == -1)
    {
        cout << "  Account number " << accNo << " not found!" << endl;
        return;
    }

    accounts[index].displayBalance();
    double amount = getValidAmount("withdraw");

    if (accounts[index].withdraw(amount))
        updateAllAccountsToFile();
}

void checkBalance()
{
    if (accountCount == 0)
    {
        cout << "  No accounts exist. Please create an account first!" << endl;
        return;
    }

    cout << "\n====================================================================" << endl;
    cout << "                         CHECK BALANCE                              " << endl;
    cout << "====================================================================" << endl;

    int accNo = getValidAccountNumber();
    int index = findAccountIndex(accNo);

    if (index == -1)
    {
        cout << "  Account number " << accNo << " not found!" << endl;
        return;
    }

    accounts[index].displayBalance();
}

void displayAllAccounts()
{
    if (accountCount == 0)
    {
        cout << "\n No accounts found in the system." << endl;
        return;
    }

    cout << "\n====================================================================" << endl;
    cout << "                    ALL ACCOUNTS IN SYSTEM                          " << endl;
    cout << "====================================================================" << endl;
    cout << "   Account No    Holder Name                 Balance                " << endl;
    cout << "====================================================================" << endl;

    for (int i = 0; i < accountCount; i++)
    {
        cout << "   " << left << setw(12) << accounts[i].getAccountNumber()
             << " " << setw(25) << accounts[i].getHolderName()
             << " $" << right << setw(12) << fixed << setprecision(2) << accounts[i].getBalance() << endl;
    }

    cout << "====================================================================" << endl;
    cout << " Total Accounts: " << accountCount << endl;
}

// =============================================
// MAIN DRIVER
// =============================================

int main()
{
    int choice;
    loadAllAccountsFromFile();

    cout << "\n====================================================================" << endl;
    cout << "              WELCOME TO BANK MANAGEMENT SYSTEM                     " << endl;
    cout << "                         Version 1.0                                " << endl;
    cout << "====================================================================" << endl;

    do
    {
        cout << "\n____________________________________________________________________" << endl;
        cout << "                            MAIN MENU                               " << endl;
        cout << "____________________________________________________________________" << endl;
        cout << "   1.  Create New Account                                           " << endl;
        cout << "   2.  Deposit Money                                               " << endl;
        cout << "   3.  Withdraw Money                                              " << endl;
        cout << "   4.  Check Balance                                               " << endl;
        cout << "   5.  Display All Accounts                                        " << endl;
        cout << "   0.  Exit                                                        " << endl;
        cout << "____________________________________________________________________" << endl;
        cout << " Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            clearInputStream();
            cout << "  Please enter a valid number (0-5)!" << endl;
            continue;
        }
        clearInputStream();

        switch (choice)
        {
        case 1:
            createAccount();
            break;
        case 2:
            depositMoney();
            break;
        case 3:
            withdrawMoney();
            break;
        case 4:
            checkBalance();
            break;
        case 5:
            displayAllAccounts();
            break;
        case 0:
            cout << "\n====================================================================" << endl;
            cout << "        THANK YOU FOR USING OUR BANK MANAGEMENT SYSTEM!             " << endl;
            cout << "                    Have a great day!                               " << endl;
            cout << "====================================================================" << endl;
            break;
        default:
            cout << "  Invalid choice! Please enter a number between 0 and 5." << endl;
        }
    } while (choice != 0);

    return 0;
}

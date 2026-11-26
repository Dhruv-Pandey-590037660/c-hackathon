#include <stdio.h>
#include <string.h>

#define MAX 10
#define MIN_BALANCE 500

typedef struct {
    int accNo;
    char name[30];
    int pin;
    float balance;
} Account;

Account accounts[MAX] = {
    {1001, "Dhruv", 1234, 10000},
    {1002, "Aman", 4321, 5000}
};

int totalAccounts = 2;

void saveAccounts() {
    FILE *fp = fopen("accounts.dat", "wb");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    fwrite(&totalAccounts, sizeof(int), 1, fp);
    fwrite(accounts, sizeof(Account), totalAccounts, fp);

    fclose(fp);
}


void loadAccounts() {
    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL) {
        printf("No previous data found. Using default accounts.\n");
        saveAccounts();
        return;
    }

    fread(&totalAccounts, sizeof(int), 1, fp);
    fread(accounts, sizeof(Account), totalAccounts, fp);

    fclose(fp);
}


int findAccount(int accNo) {
    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].accNo == accNo)
            return i;
    }
    return -1;
}


int login() {
    int accNo, pin;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    int index = findAccount(accNo);

    if (index == -1) {
        printf("Account not found!\n");
        return -1;
    }

    printf("Enter PIN: ");
    scanf("%d", &pin);

    if (pin == accounts[index].pin)
        return index;

    printf("Wrong PIN!\n");
    return -1;
}


void deposit(Account *acc) {
    float amount;

    printf("Enter deposit amount: Rs. ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount!\n");
        return;
    }

    acc->balance += amount;
    saveAccounts();

    printf("Deposit successful!\n");
    printf("New Balance: Rs. %.2f\n", acc->balance);
}

void withdraw(Account *acc) {
    float amount;

    printf("Enter withdrawal amount: Rs. ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount!\n");
    }
    else if (acc->balance - amount < MIN_BALANCE) {
        printf("Minimum Rs. 500 balance must remain!\n");
    }
    else {
        acc->balance -= amount;
        saveAccounts();

        printf("Withdrawal successful!\n");
        printf("Remaining Balance: Rs. %.2f\n", acc->balance);
    }
}


void transfer(Account *sender) {
    int accNo;
    float amount;

    printf("Enter receiver account number: ");
    scanf("%d", &accNo);

    int index = findAccount(accNo);

    if (index == -1) {
        printf("Receiver not found!\n");
        return;
    }

    if (accounts[index].accNo == sender->accNo) {
        printf("Cannot transfer to your own account!\n");
        return;
    }

    printf("Enter amount: Rs. ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount!\n");
    }
    else if (sender->balance - amount < MIN_BALANCE) {
        printf("Insufficient balance!\n");
    }
    else {
        sender->balance -= amount;
        accounts[index].balance += amount;

        saveAccounts();

        printf("Transfer successful to %s!\n",
               accounts[index].name);
    }
}
void changePin(Account *acc) {
    int oldPin, newPin;

    printf("Enter old PIN: ");
    scanf("%d", &oldPin);

    if (oldPin != acc->pin) {
        printf("Wrong PIN!\n");
        return;
    }

    printf("Enter new 4-digit PIN: ");
    scanf("%d", &newPin);

    if (newPin < 1000 || newPin > 9999) {
        printf("PIN must contain 4 digits!\n");
        return;
    }

    acc->pin = newPin;
    saveAccounts();

    printf("PIN changed successfully!\n");
}

int main() {

    
    loadAccounts();

    int index = login();

    if (index == -1)
        return 0;

    Account *user = &accounts[index];
    int choice;

    do {
        printf("\n===== C BANK ATM =====\n");
        printf("Welcome %s\n", user->name);

        printf("1. Check Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Transfer Money\n");
        printf("5. Change PIN\n");
        printf("0. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Balance: Rs. %.2f\n",
                       user->balance);
                break;

            case 2:
                deposit(user);
                break;

            case 3:
                withdraw(user);
                break;

            case 4:
                transfer(user);
                break;

            case 5:
                changePin(user);
                break;

            case 0:
                printf("Thank you for using C Bank ATM!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);

    return 0;
}
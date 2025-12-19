#include "header.h"

void makeTransaction() {
    printHeader("MAKE TRANSACTION");
    
    int accId;
    printf("Enter Account ID: ");
    scanf("%d", &accId);
    clearInputBuffer();
    
    int index = -1;
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountId == accId && accounts[i].userId == currentUser.id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf("Account not found or you don't have permission!\n");
        sleep(1);
        return;
    }
    
    // Проверка типа аккаунта
    if (strcmp(accounts[index].type, "fixed01") == 0 ||
        strcmp(accounts[index].type, "fixed02") == 0 ||
        strcmp(accounts[index].type, "fixed03") == 0) {
        printf("Error: Fixed deposit accounts cannot make transactions!\n");
        sleep(2);
        return;
    }
    
    printf("\nAccount Balance: $%.2f\n", accounts[index].balance);
    printf("\n1. Deposit\n");
    printf("2. Withdraw\n");
    printf("Choice: ");
    
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    double amount;
    printf("Enter amount: $");
    scanf("%lf", &amount);
    clearInputBuffer();
    
    switch (choice) {
        case 1: // Deposit
            accounts[index].balance += amount;
            printf("Deposit successful! New balance: $%.2f\n", accounts[index].balance);
            break;
        case 2: // Withdraw
            if (amount > accounts[index].balance) {
                printf("Insufficient funds!\n");
                sleep(1);
                return;
            }
            accounts[index].balance -= amount;
            printf("Withdrawal successful! New balance: $%.2f\n", accounts[index].balance);
            break;
        default:
            printf("Invalid choice!\n");
            sleep(1);
            return;
    }
    
    saveAccountsToFile();
    sleep(1);
}
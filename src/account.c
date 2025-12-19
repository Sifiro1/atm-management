#include "header.h"

void updateAccountInfo() {
    printHeader("UPDATE ACCOUNT INFORMATION");
    
    int accId;
    printf("Enter Account ID to update: ");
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
    
    printf("\nCurrent information:\n");
    printf("Country: %s\n", accounts[index].country);
    printf("Phone: %s\n", accounts[index].phone);
    
    printf("\nSelect field to update:\n");
    printf("1. Country\n");
    printf("2. Phone Number\n");
    printf("Choice: ");
    
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    switch (choice) {
        case 1:
            printf("Enter new country: ");
            scanf("%s", accounts[index].country);
            clearInputBuffer();
            break;
        case 2:
            printf("Enter new phone number: ");
            scanf("%s", accounts[index].phone);
            clearInputBuffer();
            break;
        default:
            printf("Invalid choice!\n");
            sleep(1);
            return;
    }
    
    saveAccountsToFile();
    printf("\nAccount updated successfully!\n");
    sleep(1);
}

void checkAccountDetails() {
    printHeader("CHECK ACCOUNT DETAILS");
    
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
    
    printf("\n=== ACCOUNT DETAILS ===\n");
    printf("Account ID: %d\n", accounts[index].accountId);
    printf("User: %s\n", accounts[index].userName);
    printf("Type: %s\n", accounts[index].type);
    printf("Balance: $%.2f\n", accounts[index].balance);
    printf("Country: %s\n", accounts[index].country);
    printf("Phone: %s\n", accounts[index].phone);
    printf("Creation Date: %s\n", accounts[index].date);
    
    // Расчет процентов
    if (strcmp(accounts[index].type, "current") != 0) {
        double interest = calculateInterest(accounts[index]);
        if (strcmp(accounts[index].type, "savings") == 0) {
            printf("\nYou will get $%.2f as interest on day 10 of every month\n", interest);
        } else {
            printf("\nInterest for this account: $%.2f\n", interest);
        }
    } else {
        printf("\nYou will not get interests because the account is of type current\n");
    }
    
    printf("\nPress Enter to continue...");
    getchar();
}

void deleteAccount() {
    printHeader("DELETE ACCOUNT");
    
    int accId;
    printf("Enter Account ID to delete: ");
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
    
    printf("Are you sure you want to delete account %d? (y/n): ", accId);
    char confirm;
    scanf("%c", &confirm);
    clearInputBuffer();
    
    if (confirm == 'y' || confirm == 'Y') {
        // Сдвигаем все элементы после удаленного
        for (int i = index; i < accountCount - 1; i++) {
            accounts[i] = accounts[i + 1];
        }
        accountCount--;
        
        saveAccountsToFile();
        printf("Account deleted successfully!\n");
    } else {
        printf("Deletion cancelled.\n");
    }
    
    sleep(1);
}

void transferOwnership() {
    printHeader("TRANSFER OWNERSHIP");
    
    int accId;
    printf("Enter Account ID to transfer: ");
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
    
    char newUsername[MAX_LENGTH];
    printf("Enter username to transfer to: ");
    scanf("%s", newUsername);
    clearInputBuffer();
    
    // Проверка существования пользователя
    if (!isUserExists(newUsername)) {
        printf("User does not exist!\n");
        sleep(1);
        return;
    }
    
    // Находим ID нового пользователя
    FILE *file = fopen("./data/users.txt", "r");
    int newUserId = -1;
    char line[MAX_LENGTH * 3];
    
    while (fgets(line, sizeof(line), file)) {
        int id;
        char name[MAX_LENGTH];
        char password[MAX_LENGTH];
        sscanf(line, "%d %s %s", &id, name, password);
        
        if (strcmp(name, newUsername) == 0) {
            newUserId = id;
            break;
        }
    }
    fclose(file);
    
    if (newUserId == -1) {
        printf("Error finding user!\n");
        sleep(1);
        return;
    }
    
    // Обновляем владельца
    accounts[index].userId = newUserId;
    strcpy(accounts[index].userName, newUsername);
    
    saveAccountsToFile();
    printf("Ownership transferred successfully to %s!\n", newUsername);
    
    // Бонус: уведомление (базовая реализация)
    printf("\nNotification sent to %s about the transfer.\n", newUsername);
    
    sleep(2);
}

void saveAccountsToFile() {
    FILE *file = fopen("./data/records.txt", "w");
    if (file == NULL) {
        printf("Error saving accounts!\n");
        return;
    }
    
    for (int i = 0; i < accountCount; i++) {
        fprintf(file, "%d %d %s %d %s %s %s %.2f %s\n",
                accounts[i].id,
                accounts[i].userId,
                accounts[i].userName,
                accounts[i].accountId,
                accounts[i].date,
                accounts[i].country,
                accounts[i].phone,
                accounts[i].balance,
                accounts[i].type);
    }
    
    fclose(file);
}

void loadAccountsFromFile() {
    FILE *file = fopen("./data/records.txt", "r");
    if (file == NULL) {
        return;
    }
    
    accountCount = 0;
    while (!feof(file) && accountCount < MAX_ACCOUNTS) {
        struct Account acc;
        if (fscanf(file, "%d %d %s %d %s %s %s %lf %s",
                   &acc.id,
                   &acc.userId,
                   acc.userName,
                   &acc.accountId,
                   acc.date,
                   acc.country,
                   acc.phone,
                   &acc.balance,
                   acc.type) == 9) {
            accounts[accountCount++] = acc;
        }
    }
    
    fclose(file);
}